# Relatório: Monitor ambiental de temperatura e umidade com alarme

O monitor (Blackpill STM32F411, sensor AHT20 e display OLED SSD1306 no mesmo barramento I2C) funciona em protoboard com sensor real, e a placa-base foi projetada e passou no DRC sem violações; faltam quatro medições de validação e a sessão de GDB.

## 1. Objetivo e escopo

O projeto mede temperatura e umidade com um AHT20, mostra os valores em um display OLED SSD1306 (ambos no I2C1) e envia uma linha por segundo ao PC pela USART2. Dois botões ajustam o limite de alarme; acima dele, um LED vermelho e um buzzer indicam o alarme, com histerese de 0,5 °C. Todo o firmware é bare-metal, com acesso direto aos registradores, compilado com arm-none-eabi-gcc e Makefile.

O grupo tem três integrantes, então o escopo é o obrigatório (GPIO, um barramento, esquemático, layout) mais dois itens opcionais: o uso de timer na leitura (SysTick) e um segundo barramento (UART com o PC).

| Integrante | Frente principal | Revisa |
| --- | --- | --- |
| Bruno Borges Medeiros | Hardware: esquemático e layout no Altium, DRC/ERC, Gerbers, BOM, 3D | Firmware (mapa de pinos) |
| Gabriella Costa Oliveira | Firmware: drivers, sensor, display, aplicação | Esquemático |
| Kairo de Melo Sousa | Validação e documentação: plano de testes, capturas, GDB, relatório, README | Layout e firmware |

O microcontrolador é o STM32F411CEU6, na placa WeAct Blackpill encaixada na placa-base. A escolha segue a proposta: tem I2C, USART, timers, SysTick e EXTI, 512 KB de Flash e 128 KB de SRAM, o grupo já tinha as placas e o ST-LINK, e o módulo evita soldar um QFN de 48 pinos. Como o chip não está solto na placa, o circuito mínimo do MCU (reset, boot, desacoplamento de VDD/VDDA, cristal) já existe na Blackpill e não aparece no esquemático da placa-base.

## 2. Arquitetura e mapa de pinos

A placa-base recebe 5 V, protege a entrada e gera 3,3 V para o sensor e o display; a Blackpill lê os botões, conversa com o AHT20 e o OLED pelo I2C1, aciona LEDs e buzzer e envia os dados ao PC pela USART2.

![diagrama de blocos · 7 blocos](imagens/diagrama-de-blocos.png)

| Pino | Função | Configuração | Nível e ligação |
| --- | --- | --- | --- |
| PB12 | Botão 1 (+1 °C) | Entrada | Pull-up de 10 kΩ para 3,3 V; apertado = 0 |
| PB13 | Botão 2 (−1 °C) | Entrada | Pull-up de 10 kΩ para 3,3 V; apertado = 0 |
| PB14 | LED verde | Saída push-pull | 330 Ω; aceso = 1 |
| PB15 | LED vermelho | Saída push-pull | 330 Ω; aceso = 1 |
| PB0 | Buzzer | Saída push-pull | 1 kΩ até a base do BC337; apita = 1 |
| PB6 / PB7 | I2C1 SCL / SDA | AF4, dreno aberto | Pull-up de 4,7 kΩ para 3,3 V |
| PA2 / PA3 | USART2 TX / RX | AF7 | 115200 bit/s, 8N1; vai ao adaptador USB-serial |
| PA13 / PA14 | SWDIO / SWCLK | SWD | ST-LINK |

## 3. Esquemático e memória de cálculo

O esquemático (Altium Designer) é hierárquico, em cinco folhas: `00_Top` interliga os blocos; `01_Alimentacao` tem o borne J1, o fusível rearmável F1 (PTC 500 mA), o diodo Schottky D1 (1N5817, contra inversão de polaridade) e o LDO U1 (AP2112K-3.3, EN ligado à entrada) com C1 e C2 de 10 µF; `02_Blackpill` mapeia os 40 pinos das barras P1 e P2; `03_Perifericos` reúne botões, LEDs, driver do buzzer e pull-ups do I2C; `04_Conectores` leva AHT20 (P3), USB-serial (P4) e OLED (P5). O projeto foi relatado com 0 erros no ERC.

As proteções de entrada e saída são: resistores de 330 Ω nos LEDs, pull-ups de 10 kΩ nos botões, pull-ups de 4,7 kΩ no I2C, resistor de 1 kΩ na base do BC337 com 10 kΩ de base para GND (mantém o buzzer desligado até o pino ser configurado) e o diodo 1N4148 em paralelo com o buzzer (roda-livre). Não há proteção ESD dedicada: a placa é de bancada e as entradas são botões na própria placa.

### Consumo

O pior caso soma 165,94 mA na entrada de 5 V, 67 % abaixo do limite de 500 mA do fusível; o ramo de 3,3 V pede 35,94 mA, 94 % abaixo dos 600 mA do LDO.

| Bloco | Barramento | Típica (mA) | Máxima (mA) |
| --- | --- | --- | --- |
| Blackpill | +5V\_PROT | 45,0 | 100,0 |
| Buzzer ativo | +5V\_PROT | 0,0 | 30,0 |
| AHT20 | +3V3 | 0,25 | 1,0 |
| Display OLED | +3V3 | 15,0 | 25,0 |
| LEDs (330 Ω, (3,3 − 2,0) V / 330 Ω) | +3V3 | 3,94 | 7,88 |
| Pull-ups do I2C e botões | +3V3 | 0,50 | 2,06 |
| Subtotal do LDO | +3V3 | 19,69 | 35,94 |
| Total na entrada J1 | +5V\_IN | 64,69 | 165,94 |

### Queda de tensão e regulação

No pior caso, o PTC (≈ 0,25 Ω) perde 0,04 V e o Schottky, 0,32 V, deixando 4,64 V em +5V\_PROT. O dropout máximo do AP2112K é 0,25 V, então ele precisa de 3,55 V na entrada e a margem é 1,09 V. A potência no LDO é (4,64 − 3,30) V × 35,94 mA = 48,2 mW, com elevação abaixo de 10 °C usando θJA ≈ 200 °C/W. Nas trilhas de 0,8 mm (≈ 0,61 mΩ/mm), 100 mm a 166 mA dão 10,1 mV (0,20 %).

### Pull-ups do I2C

Com IOL = 3 mA, VOL = 0,4 V, tempo de subida de 1000 ns e capacitância de barramento de 100 pF:

```latex
R_{min} = \frac{3{,}3 - 0{,}4}{3\,\text{mA}} \approx 0{,}97\,\text{k}\Omega \qquad R_{max} = \frac{1000\,\text{ns}}{0{,}8473 \times 100\,\text{pF}} \approx 11{,}8\,\text{k}\Omega
```

Os 4,7 kΩ ficam dentro da faixa e dão tempo de subida de cerca de 400 ns. Os módulos AHT20 e OLED costumam ter pull-ups próprios; mesmo com os pull-ups de 4,7 kΩ dos dois módulos em paralelo com os da placa, o valor equivalente (≈ 1,57 kΩ) continua acima do mínimo de 0,97 kΩ.

![Folha 01_Alimentacao](imagens/H1-alimentacao.png)

Figura H1. Folha 01\_Alimentacao: borne J1, PTC F1, Schottky D1, LDO U1 e capacitores C2 (entrada) e C1 (saída).

![Folha 02_Blackpill](imagens/H2-blackpill.png)

Figura H2. Folha 02\_Blackpill: barras P1 e P2 com os sinais usados.

![Folha 03_Perifericos](imagens/H3-perifericos.png)

Figura H3. Folha 03\_Perifericos: botões, driver do buzzer, LEDs e pull-ups do I2C. Os rótulos LED\_VERM e LED\_VERDE estão trocados em relação às cores dos LEDs (seção 8).

![Folha 04_Conectores](imagens/H4-conectores.png)

Figura H4. Folha 04\_Conectores: AHT20 (P3), USB-serial (P4) e OLED (P5).

## 4. Layout da PCB

A placa tem 2 camadas e 105 × 85 mm, com quatro furos de fixação M3 (Ø 3,2 mm) nos cantos. As trilhas de potência (+5V\_IN, +5V\_PROT, +3V3) têm 0,8 mm e as de sinal (I2C, UART, GPIO), 0,3 mm. A rede GND é um preenchimento de cobre nas duas faces, o que dá retorno de baixa impedância aos sinais. As barras P1 e P2 ficam no centro e os conectores dos módulos, na borda superior, junto às trilhas do I2C e da UART, que são curtas.

O DRC de 03/12/2026 (19:02) deu 0 violações e 0 avisos nas 15 regras do projeto, entre elas folga de 0,254 mm, curto-circuito, rede não roteada, largura de 0,25 a 1,5 mm (0,5 a 1,5 mm nas redes de potência), furo mínimo e folga entre furos. Duas dessas 15, de serigrafia, estavam desativadas. Os desacoplamentos do MCU ficam na própria Blackpill; na placa-base, C2 fica na entrada e C1 na saída do LDO.

Os arquivos de saída estão prontos para a fabricante: Gerbers das duas camadas (cobre, máscara, serigrafia e pasta), camada mecânica 1 e furos NC Drill (72 furos em 9 diâmetros). Também há BOM em CSV, PDF do esquemático e do layout, e as capturas 3D. A fabricação não entra no escopo: o prazo de uma fabricante externa não cabe até 14/12, então o firmware foi validado na protoboard, que segue o mesmo esquemático.

![Layout, camada superior](imagens/H5-layout-top.png)

Figura H5. Layout, camada superior (componentes, serigrafia e trilhas).

![Layout, camada inferior](imagens/H6-layout-bottom.png)

Figura H6. Layout, camada inferior (plano de GND e trilhas).

![Vista 3D superior da placa](imagens/H7-3d-top.png)

Figura H7. Vista 3D, face superior.

![Vista 3D inferior da placa](imagens/H8-3d-bottom.png)

Figura H8. Vista 3D, face inferior.

## 5. Firmware

O firmware é bare-metal e modular, em quatro camadas dentro de `firmware/`: `stm32/` (drivers de registrador: GPIO, I2C1, USART2, SysTick, RCC), `bsp/` (tabela de pinos e `board.h`), `hal/` (estilo Arduino: `digitalWrite`, `millis`, botão, serial, AHT20, SSD1306) e `app/` (`monitor.c`). Nada usa HAL da ST nem CubeMX. O `make` compila com arm-none-eabi-gcc (`-mcpu=cortex-m4 -mthumb -O0`) e gera um binário com 6792 bytes de código, 48 de dados e 1080 de BSS, checado na preparação deste relatório.

### Clock

O sistema roda no cristal externo de 25 MHz (HSE), sem PLL, e APB1 fica em 25 MHz. Com o HSI de 16 MHz, a UART entregava letras com um bit trocado; com o HSE o texto chega sem erro. O divisor da USART2 é BRR = 217 (25 MHz / 115200), com erro de 0,006 %, e o I2C usa CCR = 125 e TRISE = 26 para 100 kHz. Esta é a justificativa do clock pedida no enunciado.

### GPIO e debounce

PB12 e PB13 são entradas, PB14, PB15 e PB0 são saídas push-pull, todos configurados pelos registradores do GPIOB. Os botões não têm capacitor: o debounce é por software, porque um contato mecânico oscila por alguns milissegundos ao fechar. A cada mudança de leitura o cronômetro recomeça, e o novo estado só vale depois de 20 ms estável; só a transição para “apertado” conta um toque. A rotina não bloqueia o laço principal.

### Timer e aplicação

O SysTick gera uma interrupção a cada 1 ms (recarga de 25 000 ciclos) e alimenta `millis()`. A leitura do sensor ocorre a cada 1000 ms; a espera de 80 ms da medição é feita sem travar o laço. O alarme liga acima do limite e só desliga abaixo do limite menos 0,5 °C; com alarme, o buzzer apita 200 ms a cada 1 s. Sem sensor, o programa usa uma temperatura simulada de 24,0 a 34,0 °C e marca “(simulado)”. A interrupção externa (EXTI) não foi implementada: os botões são lidos por varredura, e o item opcional do grupo é cumprido pelo timer.

### Protocolo I2C

O I2C1 é mestre em modo padrão (100 kHz), endereços de 7 bits. Uma transação é START, byte de endereço (endereço × 2 + R/W), ACK do escravo, bytes de dados e STOP; cada espera tem limite de 50 000 voltas, e a falta de ACK é tratada como erro.

**AHT20 (0x38).** Na inicialização lê o byte de estado e, se o bit 3 (calibrado) estiver zerado, envia `0xBE 0x08 0x00`. Cada medição envia `0xAC 0x33 0x00`, espera 80 ms e lê 7 bytes: estado, 20 bits de umidade, 20 bits de temperatura e CRC-8 (polinômio 0x31, valor inicial 0xFF). A leitura é descartada se o bit de ocupado estiver ligado ou o CRC não fechar. O firmware converte em décimos, com inteiros:

```latex
UR = \frac{S_{UR}}{2^{20}} \times 100\,\% \qquad T = \frac{S_T}{2^{20}} \times 200 - 50\,^\circ\text{C}
```

**SSD1306 (0x3C).** Cada transação começa com um byte de controle: `0x00` para comandos e `0x40` para dados. A tela de 128 × 64 é 8 páginas de 128 bytes e fica em um framebuffer de 1 KB na RAM. A inicialização liga a bomba de carga (`0x8D 0x14`), usa endereçamento horizontal e acende o display (`0xAF`). O firmware envia uma página por volta do laço, para não atrasar os botões; pelas contas de 9 pulsos por byte a 100 kHz, cada página leva cerca de 12 ms.

### UART

A USART2 transmite a 115200 bit/s, 8N1, sem controle de fluxo. Cada segundo sai uma linha como `T=28.0C UR=63.7% LIMITE=30C ESTADO=OK`, terminada em CR LF.

## 6. Plano de testes e resultados

Dos 12 critérios, 7 foram atendidos com evidência, 4 dependem de medições que ainda não foram feitas e 1 (EXTI) não foi implementado. Os testes de barramento usaram o osciloscópio Agilent DSO1002A, com trigger em borda de descida no SDA (CH2), varredura Normal e captura única; CH1 é o SCL.

| Critério | Esperado | Obtido | Situação |
| --- | --- | --- | --- |
| Frequência do SCL | 100 kHz ± 10 % (90 a 110 kHz) | 100 kHz nas Figuras 14 e 16; 96,2 kHz na Figura 15 | Atendido |
| ACK no I2C | ACK em 0x38 e 0x3C | ACK no 9º pulso para os dois endereços (Figuras 15 e 16) | Atendido |
| Integração GPIO + I2C | Ler o sensor e acionar a saída pelo limite | AHT20 real a 28,0 °C e 63,7 % UR; mão sobe a 32,7 °C; sopro leva a umidade de 59 % a 69,4 % (Figuras 9 e 10) | Atendido |
| Alarme e histerese | Liga acima do limite; volta ao normal abaixo de limite − 0,5 °C | Limite 30 °C: alarme de 30,2 a 29,5 °C, "OK" em 29,4 °C (Figura 11) | Atendido |
| Botões com debounce | 20 toques mudam o limite em exatamente 20 °C, sem contagem dupla | 20 toques deram 20 trocas do LED no teste de GPIO; relato da Gabriella, sem captura | Atendido |
| Bit da UART | 1 / 115200 = 8,68 µs por bit | ≈ 9 µs, 10 bits em ≈ 87 µs (Figuras 12 e 13) | Atendido |
| Projeto da placa | DRC sem violações; ERC sem erros | DRC com 0 violações e 0 avisos; ERC com 0 erros, segundo o Bruno | Atendido (ERC sem relatório anexo) |
| Leitura contra referência | Diferença até 1 °C e até 5 % UR por 10 min | Não medido | Pendente |
| Período de atualização | 1 leitura por segundo (± 5 %) | SysTick a 1000 ms; não medido no osciloscópio | Pendente |
| UART por 5 min | 1 linha por segundo, sem caractere corrompido | Linhas sem erro no PuTTY (Figuras 4 e 9 a 11); teste de 5 min não feito | Pendente |
| Depuração com GDB | Breakpoint, registradores do I2C1 e do GPIO, variáveis de temperatura | Não feita | Pendente |
| Botão por EXTI | Rotina chamada a cada toque | Não implementado; os botões usam varredura | Não implementado |

O tempo de reação do alarme (critério de até 2 s) também não foi cronometrado. Pelo código, o LED muda até cerca de 1,1 s depois de a temperatura cruzar o limite (leitura de 1 s mais 80 ms de medição), mas o buzzer ainda espera sua janela de 200 ms a cada segundo, então o pior caso teórico chega perto de 2,1 s: vale cronometrar.

### Medições que faltam

| Teste | Como medir | Esperado | Resultado medido |
| --- | --- | --- | --- |
| Leitura contra referência | AHT20 ao lado de termômetro e higrômetro de referência; anotar um par de leituras por minuto durante 10 min | Diferença máxima de 1 °C e 5 % UR | a preencher |
| Período de atualização | Osciloscópio a 200 ms/div, trigger no SDA; medir o intervalo entre dois blocos de I2C | 1000 ms ± 50 ms | a preencher |
| UART por 5 min | PuTTY a 115200 com log em arquivo; contar as linhas e procurar caracteres estranhos | cerca de 300 linhas, 0 corrompidas | a preencher |
| Tempo de reação do alarme | Cronometrar da passagem do limite até o LED vermelho e até o primeiro apito | até 2 s | a preencher |

## 7. Evidências de medição

As figuras 1 a 16 são as capturas do firmware, na ordem em que os testes foram feitos; as figuras H1 a H8 mostram o esquemático, o layout e o 3D da placa. As capturas de osciloscópio (Figuras 12 a 16) são as exigidas para o barramento.

![Protoboard com as entradas e saídas digitais](imagens/01-protoboard-gpio-pronta.jpg)

Figura 1. Protoboard com botões em PB12 e PB13, LEDs em PB14 e PB15 e buzzer em PB0 com o BC337; gravação pelo ST-LINK (SWD).

![UART com HSI, primeiro exemplo de erro](imagens/02-uart-hsi-erros-1.png)

Figura 2. UART com o clock interno (HSI de 16 MHz): algumas letras chegam trocadas no PuTTY, sempre com o mesmo bit invertido.

![UART com HSI, segundo exemplo de erro](imagens/03-uart-hsi-erros-2.png)

Figura 3. UART com o HSI: outro exemplo, mesmo padrão de erro.

![UART com o cristal externo, corrigida](imagens/04-uart-hse-corrigido.png)

Figura 4. UART com o cristal de 25 MHz (HSE) e BRR = 217, erro de 0,006 %: o texto chega sem erros.

![Busca de endereços I2C](imagens/05-i2c-busca-ack-0x3C.png)

Figura 5. Busca de endereços de 0x08 a 0x77. Antes de o sensor chegar, só o display (0x3C) respondeu com ACK.

![Primeiro teste do display OLED](imagens/06-display-oled-teste-2.jpg)

Figura 6. Primeiro teste do display, com driver próprio do SSD1306, fonte 5×7 e escala 2. A faixa amarela de cima é do próprio display.

![Aplicação com temperatura simulada, estado normal](imagens/07-monitor-ok.jpg)

Figura 7. Aplicação antes de o sensor chegar: 27,5 °C simulados, abaixo do limite de 30 °C, LED verde.

![Aplicação com temperatura simulada, alarme](imagens/08-monitor-alarme.jpg)

Figura 8. 32,5 °C simulados, acima do limite: "ALARME!", LED vermelho e buzzer.

![Terminal com o sensor AHT20 real](imagens/09-uart-sensor-real.png)

Figura 9. Com o sensor ligado: "sensor: ok" e leituras reais da sala (28,0 °C e 63,7 %), sem "(simulado)".

![Teste da mão e do sopro](imagens/10-uart-sensor-mao-sopro.png)

Figura 10. Segurando o sensor, a temperatura sobe até 32,7 °C; assoprando, a umidade vai de 59 % a 69,4 % em segundos.

![Histerese com o sensor real](imagens/11-uart-sensor-histerese-real.png)

Figura 11. Histerese com limite de 30 °C: o alarme liga acima de 30 °C, permanece até 29,5 °C e volta a OK em 29,4 °C. A umidade sobe enquanto o ar esfria, como esperado para a umidade relativa.

![Osciloscópio: linha de texto na UART](imagens/12-osc-uart-tx-1.jpg)

Figura 12. Osciloscópio, TX (PA2) a 100 µs/div: linha parada em 3,3 V e cada letra como um grupo de pulsos de ≈ 87 µs (10 bits).

![Osciloscópio: bits de uma letra na UART](imagens/13-osc-uart-bits-10us.jpg)

Figura 13. A 10 µs/div, o pulso mais estreito (1 bit) mede ≈ 9 µs; o valor teórico é 1/115200 = 8,68 µs.

![Osciloscópio: frequência do SCL](imagens/14-osc-i2c-scl-100khz.jpg)

Figura 14. CH1 (amarelo) = SCL e CH2 (verde) = SDA. Medida automática: 100 kHz. O SDA só muda com o SCL em nível baixo.

![Osciloscópio: START, endereço 0x38 e ACK](imagens/15-osc-i2c-0x38-ack.jpg)

Figura 15. START, endereço 0 1 1 1 0 0 0 (0x38), bit 0 (escrita) e SDA em 0 no 9º pulso: ACK do AHT20. Em seguida começa o comando 0xAC. Frequência medida: 96,2 kHz.

![Osciloscópio: endereço 0x3C e ACK do display](imagens/16-osc-i2c-0x3C-ack.jpg)

Figura 16. Capturada logo após o reset: endereço 0 1 1 1 1 0 0 (0x3C), bit 0 (escrita) e ACK no 9º pulso; depois vem o byte de controle 0x00. Frequência medida: 100 kHz.

## 8. Pontos a corrigir antes de fabricar e entregar

A revisão cruzada do esquemático, do relatório de hardware e do firmware encontrou os pontos abaixo. Os dois primeiros afetam o funcionamento da placa e devem ser conferidos com o Bruno antes de qualquer fabricação.

1. **LEDs com os nomes de rede trocados.** Na folha `03_Perifericos`, a rede `LED_VERM` alimenta R7 e o LED verde D3, e a rede `LED_VERDE` alimenta R8 e o LED vermelho DS1. No firmware, PB14 é o LED verde e PB15 o vermelho; se o esquemático está certo, na placa PB14 acenderia o LED vermelho. A correção é trocar os rótulos das redes (ou os LEDs) no esquemático e refazer a ligação no layout.
2. **Mapa dos pinos de P2.** Na folha `02_Blackpill`, o header P2 liga BTN1 e BTN2 aos pinos 4 e 5, LED\_VERDE e LED\_VERM aos pinos 6 e 7 e o I2C aos pinos 19 e 20. A lista de pinos da Blackpill no README (B12 a B15 nas primeiras posições e B6, B7 nas posições 14 e 15) não reproduz essa distância, então a correspondência com PB12 a PB15, PB6 e PB7 precisa ser conferida contra a serigrafia da placa. O header P1 (PA2, PA3, PB0, 5V, GND) bate com o firmware.
3. **Buzzer.** O componente da biblioteca (footprint PKM13EPYH4000, descrito como transdutor piezo) pode não corresponder ao buzzer ativo de 5 V da protoboard, que tem oscilador interno e funciona com nível DC (um piezo passivo exigiria um sinal alternado). Confirme o espaçamento dos terminais do buzzer comprado contra o footprint.
4. **BOM.** Os links são páginas iniciais das lojas (por exemplo, digikey.com.br), não dos componentes, e o enunciado pede links dos componentes. Os módulos AHT20 e OLED e a Blackpill não estão na lista.
5. **Texto do relatório de hardware.** Ele chama C1 de capacitor de entrada e C2 de saída do LDO, mas no esquemático C2 está na entrada (+5V\_PROT) e C1, na saída (+3V3). A proposta também falava em jumpers de solda para os pull-ups do I2C, que não existem na placa.
6. **ERC.** O pacote do Bruno tem o relatório do DRC, mas não o do ERC; vale anexar.
7. **Comentários desatualizados no firmware.** `board.h` e `time_base.c` ainda falam em 16 MHz (HSI), e o `Makefile` gera `blinky.elf`; o código já usa 25 MHz. Não afeta o funcionamento.
8. **Escopo opcional.** O README prometia EXTI e timer; só o timer (SysTick) foi feito. Como o enunciado aceita "EXTI ou timer", o item vale, mas o grupo deve decidir se implementa o EXTI ou mantém o texto ajustado.

## 9. Contribuição de cada integrante

**Bruno Borges Medeiros (hardware).** Projetou o esquemático hierárquico e o layout de 2 camadas no Altium, rodou ERC e DRC, gerou Gerbers, furos NC Drill, BOM e imagens 3D, e escreveu o relatório de hardware com a memória de cálculo de consumo e queda de tensão.

**Gabriella Costa Oliveira (firmware).** Escreveu os drivers de registrador (GPIO, I2C1, USART2, SysTick, RCC), os drivers do AHT20 e do SSD1306 e a aplicação; identificou o erro da UART com o HSI e passou o sistema ao cristal de 25 MHz; montou o protótipo e fez as capturas de osciloscópio e de terminal. O histórico de firmware tem seis commits (226f58b, 62b8a45, ac63129, 995cb1c, 3c88169, 8ae2b7d).

**Kairo de Melo Sousa (validação e documentação).** Responsável pelo plano de testes, pela comparação dos resultados com os critérios, pelo relatório e pelo README, e pela revisão do layout e do firmware. A revisão cruzada gerou a lista de pontos da seção 8. A comparação com o termômetro, a medição do período, o teste de 5 min da UART e a sessão de GDB (com a Gabriella) estão como pendências.

## 10. Conclusões

O monitor cumpre o objetivo em protoboard: lê o AHT20 pelo I2C, mostra os valores no OLED, aciona LEDs e buzzer com histerese de 0,5 °C e envia uma linha por segundo ao PC. O barramento foi validado no osciloscópio (SCL entre 96,2 e 100 kHz, ACK em 0x38 e 0x3C) e a UART mede ≈ 9 µs por bit contra 8,68 µs teóricos. O resultado mais instrutivo foi a troca do HSI pelo HSE: o erro de um bit na UART sumiu com o cristal de 25 MHz.

A placa-base passou no DRC sem violações e tem a memória de cálculo de alimentação, mas a revisão achou dois pontos que podem inutilizar partes da placa (rótulos dos LEDs e mapa de P2), por isso ela não deve ir à fabricante antes de corrigi-los. Faltam quatro medições e a sessão de GDB, e a EXTI não foi implementada.

## Apêndice A. Roteiro da sessão de GDB

A sessão ainda não foi feita; este roteiro usa os endereços do projeto e os valores que o código deve produzir. Em um terminal, `openocd -f interface/stlink.cfg -f target/stm32f4x.cfg`; em outro, `arm-none-eabi-gdb blinky.elf` (ou `gdb-multiarch`), seguido de:

```text
target extended-remote :3333
monitor reset halt
load
break aht20_ler_resultado
break botao_apertou
continue
```

Com o programa parado em `aht20_ler_resultado`, depois de `finish`, ler as variáveis (em décimos, 253 = 25,3) e os registradores com `x/wx`:

```text
print g_temp
print g_umid
print g_limite_c
print g_alarme
x/wx 0x40005404
x/wx 0x4000541c
x/wx 0x40005420
x/wx 0x40005414
x/wx 0x40004408
x/wx 0x4000440c
x/wx 0x40020410
x/wx 0x40020414
```

| Registrador | Endereço | Valor esperado | O que prova |
| --- | --- | --- | --- |
| I2C1\_CR2 | 0x40005404 | 0x19 (FREQ = 25) | Clock do APB1 de 25 MHz |
| I2C1\_CCR | 0x4000541C | 0x7D (125) | SCL de 100 kHz |
| I2C1\_TRISE | 0x40005420 | 0x1A (26) | Subida máxima de 1000 ns |
| I2C1\_SR1 | 0x40005414 | bit 6 (RXNE) ou bit 2 (BTF) conforme o ponto de parada | Estado da transação |
| USART2\_BRR | 0x40004408 | 0xD9 (217) | 115200 bit/s com 25 MHz |
| USART2\_CR1 | 0x4000440C | 0x200C (UE, TE, RE) | USART ligada, TX e RX |
| GPIOB\_IDR | 0x40020410 | bits 12 e 13 em 1 com os botões soltos | Pull-ups e nível dos botões |
| GPIOB\_ODR | 0x40020414 | bit 14 em 1 se OK; bit 15 em 1 se alarme | Estado dos LEDs |

Os valores de CR2, CCR, TRISE, BRR e CR1 vêm direto do código de `stm32_i2c.c` e `stm32_usart.c`; os de IDR e ODR vêm do mapa de pinos. Para provar a interrupção do tempo, `break systick_handler` e `continue` devem parar a cada 1 ms.

## Apêndice B. Como compilar e gravar

```text
cd firmware
make
openocd -f interface/stlink.cfg -f target/stm32f4x.cfg -c "program blinky.elf verify reset exit"
```

O `make` gera `blinky.elf` e `blinky.bin`; o terminal serial do PC usa 115200 bit/s, 8N1. O build foi executado na preparação deste relatório; o comando de gravação é o padrão do OpenOCD com ST-LINK e não foi testado aqui, sem a placa.
