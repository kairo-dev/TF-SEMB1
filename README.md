# Monitor Ambiental de Temperatura e Umidade com Alarme

Projeto final de **Sistemas Embarcados I** — FEELT/UFU

Placa-base para a **Blackpill STM32F411** que mede temperatura e umidade com um sensor **AHT20** e mostra os valores em um display **OLED**, ambos via I2C. Dois botões ajustam o limite de alarme; LEDs e um buzzer indicam o estado. Quando a temperatura passa do limite, o sistema aciona o alarme e envia os dados ao PC pela UART.

Todo o firmware é **bare-metal**, com acesso direto aos registradores.

**Situação (12/12/2026):** o firmware está completo e testado em protoboard com o sensor real. A placa-base (68 × 72 mm) foi corrigida em 11/12: o mapa dos headers P1 e P2 agora confere com a Blackpill e o DRC deu 0 violações. Ainda faltam ajustes no esquemático (LEDs, cor do D4 e buzzer), quatro medições de validação e a sessão de GDB (seção 10). O relatório está em [`Relatorio/Relatorio.md`](Relatorio/Relatorio.md) e as capturas, em [`docs/evidencias/`](docs/evidencias/).

---

## 1. Integrantes e divisão de tarefas

Cada integrante é responsável principal por uma frente e revisor das outras duas. Todos terão commits no repositório do projeto.

| Integrante | Frente principal | Responsabilidades | Revisa |
|---|---|---|---|
| Bruno Borges Medeiros | Hardware | Esquemático e layout da PCB no Altium, DRC/ERC, Gerbers, BOM e visualização 3D | Firmware (mapa de pinos) |
| Gabriella Costa Oliveira | Firmware | Drivers (GPIO, I2C, UART, timer, EXTI), driver do sensor e do display, aplicação | Esquemático |
| Kairo de Melo Sousa | Validação e documentação | Plano de testes, capturas com analisador lógico, sessão de depuração com GDB, relatório e README | Layout da PCB e firmware |

Como o grupo tem 3 integrantes, o escopo inclui os requisitos obrigatórios e dois itens opcionais:

- **Item 1:** timer na leitura (SysTick de 1 ms). A interrupção externa (EXTI), prevista na proposta, não foi implementada: os botões são lidos por varredura, com debounce de 20 ms por software.
- **Item 2:** um segundo barramento, UART com o PC.

---

## 2. Diagrama de blocos

```mermaid
flowchart LR
    ALIM["<b>Alimentação</b><br/>Entrada 5 V, PTC e Schottky<br/>LDO AP2112K de 3,3 V"]
    ENT["<b>Entradas (GPIO)</b><br/>2 botões com pull-up de 10 kΩ"]
    STLINK["<b>ST-LINK (SWD)</b><br/>Gravação e depuração com GDB"]
    MCU(["<b>Blackpill STM32F411</b><br/>Cortex-M4, clock de 25 MHz (HSE)"])
    I2C["<b>I2C1 · PB6/PB7 · 100 kHz</b><br/>AHT20: temperatura e umidade<br/>OLED SSD1306: display 128×64"]
    SAIDAS["<b>Saídas (GPIO)</b><br/>LED verde e LED vermelho<br/>Buzzer acionado por BC337"]
    UART["<b>USART2 · 115200 bit/s</b><br/>Adaptador USB-serial até o PC"]

    ALIM -- "5 V" --> MCU
    ENT --> MCU
    STLINK --> MCU
    MCU --> I2C
    MCU --> SAIDAS
    MCU --> UART
```

A placa-base recebe 5 V, protege a entrada e gera 3,3 V para o sensor e o display. A Blackpill fica no centro: lê os botões, conversa com o AHT20 e o OLED pelo I2C, aciona LEDs e buzzer e envia os dados ao PC pela UART.

---

## 3. Lista preliminar de componentes

A lista cobre a placa-base e os módulos externos. Os valores finais são os do esquemático e do BOM do Altium (`Hardware/`, arquivo `BOM_Monitor_Ambiental.xlsx`, 21 linhas); o BOM não inclui a Blackpill e os módulos AHT20 e OLED.

| Qtd | Componente | Função | Datasheet |
|---|---|---|---|
| 1 | WeAct Blackpill STM32F411CEU6 | Microcontrolador (encaixado na placa-base) | WeAct · STM32F411CE |
| 1 | Módulo AHT20 | Sensor de temperatura e umidade (I2C) | AHT20 |
| 1 | Display OLED 0,96" 128×64 (SSD1306, I2C) | Interface com o usuário | SSD1306 |
| 1 | Regulador LDO AP2112K-3.3 | 3,3 V para sensor e display | AP2112 |
| 1 | Diodo Schottky 1N5817 | Proteção contra inversão de polaridade | 1N5817 |
| 1 | Fusível rearmável PTC 500 mA | Proteção contra sobrecorrente | genérico |
| 1 | Buzzer ativo 5 V | Alarme sonoro | genérico |
| 1 | Transistor NPN BC337 + resistor de base 1 kΩ | Acionamento do buzzer | BC337 |
| 1 | Diodo 1N4148 | Roda-livre do buzzer | 1N4148 |
| 2 | LED 5 mm (verde e vermelho) + resistor 330 Ω | Indicação de estado e alarme | Würth 151051VS04000 (verde); o vermelho ainda precisa de outro código |
| 2 | Botão táctil 6×6 mm + pull-up de 10 kΩ | Ajuste do limite (debounce no firmware) | genérico |
| 2 | Resistor 4,7 kΩ | Pull-up do I2C (SCL e SDA) | genérico |
| 2 | Capacitor cerâmico 10 µF / 25 V | Entrada (C2) e saída (C1) do LDO | genérico |
| — | Barras de pinos fêmea, borne de 2 vias, conectores de 4 e 3 pinos | Blackpill, alimentação, módulos I2C e UART | genérico |
| 1 | Adaptador USB-serial (CH340 ou CP2102) | Ligação UART com o PC | genérico |

Os datasheets foram conferidos pelo grupo em 23/11/2026, incluindo o do BC337 (documento BC337-FSC/D da onsemi).

---

## 4. Microcontrolador escolhido e justificativa

O grupo usará o **STM32F411CEU6** na placa WeAct Blackpill, encaixada por barras de pinos na placa-base projetada pelo grupo.

- **Periféricos:** tem I2C, USART, timers de uso geral, SysTick, EXTI e ADC, que cobrem os requisitos e os opcionais com folga.
- **Desempenho e memória:** Cortex-M4 de até 100 MHz (o firmware roda a 25 MHz, com o cristal externo, sem PLL), 512 KB de Flash e 128 KB de SRAM, muito acima do necessário para o firmware e o framebuffer de 1 KB do display.
- **Disponibilidade e custo:** o grupo já possui as placas e o gravador ST-LINK usados na disciplina, então o custo do MCU é zero.
- **Continuidade:** é o microcontrolador estudado nas aulas, com startup, linker script e drivers de GPIO e SysTick já desenvolvidos nos laboratórios.
- **Encapsulamento:** usar a Blackpill evita soldar um QFN de 48 pinos e mantém o foco do layout nos periféricos, na alimentação e no barramento.

---

## 5. Barramento e dispositivos externos

O barramento obrigatório é o **I2C**, com dois dispositivos externos reais. A **UART** com o PC é o segundo barramento (item opcional).

| Barramento | Periférico e pinos | Dispositivo | Endereço / formato | Taxa |
|---|---|---|---|---|
| I2C (obrigatório) | I2C1: PB6 (SCL), PB7 (SDA) | Sensor de temperatura e umidade AHT20 | 0x38 (7 bits) | 100 kHz (Standard mode) |
| I2C (obrigatório) | I2C1: PB6 (SCL), PB7 (SDA) | Display OLED 128×64 com controlador SSD1306 | 0x3C (7 bits) | 100 kHz |
| UART (opcional) | USART2: PA2 (TX), PA3 (RX) | PC, via adaptador USB-serial | 8N1, sem controle de fluxo | 115200 bit/s |

### Clock e taxa da UART

O firmware usa o cristal externo de 25 MHz (HSE), sem PLL. Com o HSI de 16 MHz a UART entregava letras com um bit trocado; com o HSE o texto chega sem erro. O divisor da USART2 é BRR = 217 (erro de 0,006 %) e o I2C1 usa CCR = 125 e TRISE = 26 para 100 kHz.

### Protocolo do AHT20

O firmware envia o comando de medição `0xAC 0x33 0x00`, espera cerca de 80 ms e lê 7 bytes: estado, 20 bits de umidade, 20 bits de temperatura e CRC. A conversão é:

```
UR = S / 2^20 × 100 %
T  = S / 2^20 × 200 − 50 °C
```

### Dimensionamento dos pull-ups do I2C

O barramento usa resistores de **4,7 kΩ** para 3,3 V, dentro da faixa calculada abaixo (corrente máxima de 3 mA em nível baixo, tempo de subida de 1000 ns e capacitância estimada do barramento de 100 pF). Os módulos AHT20 e OLED costumam ter pull-ups próprios, que ficam em paralelo com os da placa; mesmo com os de dois módulos de 4,7 kΩ, o equivalente (≈ 1,57 kΩ) continua acima do mínimo de 0,97 kΩ. A placa não tem jumpers de solda para desligar os seus.

```
R mínimo = (VDD − VOL) / IOL = (3,3 V − 0,4 V) / 3 mA ≈ 0,97 kΩ
R máximo = tr / (0,8473 × Cb) = 1000 ns / (0,8473 × 100 pF) ≈ 11,8 kΩ
```

A validação será feita com analisador lógico, capturando a transação com o AHT20 (endereço, ACK, comando e dados) e medindo a frequência do SCL.

---

## 6. Montagem na protoboard

Como ligar a Blackpill, o AHT20, o display, os botões, os LEDs, o buzzer e o adaptador USB-serial numa protoboard, para testar o firmware antes da placa.

> **Na protoboard não entram** o regulador AP2112K, o fusível PTC, o diodo 1N5817 e o borne: eles são da placa-base. Aqui a Blackpill é alimentada pelo cabo USB-C e já fornece +5V e +3V3 nos próprios pinos.

### 6.1 Visão geral: tudo montado

Os furos abaixo seguem a numeração impressa na protoboard de 830 furos: colunas de 1 a 63 e linhas de **a** a **j**. Todos os furos de uma mesma coluna, de a até e, estão ligados entre si; o mesmo vale de f até j. O vão do meio separa os dois grupos.

- A Blackpill fica no meio, nas **colunas 3 a 22**, com o USB-C à esquerda: os pinos de cima na **linha c** e os de baixo na **linha h**.
- Trilhas de cima: **+5V** e **GND**. Trilhas de baixo: **+3V3** e **GND**.
- Um fio na ponta direita liga o GND de cima ao GND de baixo.
- Ao encaixar a Blackpill, confira se as linhas c e h ficam livres nos furos certos da sua protoboard. Algumas placas só deixam uma linha livre de cada lado.

Se usar outros furos, o que importa são as ligações; a posição abaixo é só uma sugestão para montar sem dúvida.

**Blackpill (colunas 3 → 22):**

| Fileira | Pinos, da coluna 3 à 22 |
|---|---|
| Cima (linha c) | VB, C13, C14, C15, R, A0, A1, A2, A3, A4, A5, A6, A7, B0, B1, B2, B10, 3V3, G, 5V |
| Baixo (linha h) | B12, B13, B14, B15, A8, A9, A10, A11, A12, A15, B3, B4, B5, B6, B7, B8, B9, 5V, G, 3V3 |

**Posição de cada bloco:**

| Bloco | Ligação | Furo |
|---|---|---|
| Alimentação | 5V (cima) → trilha +5V | coluna 22, linha a |
| Alimentação | G (cima) → trilha GND de cima | coluna 21, linha b |
| Alimentação | 3V3 (baixo) → trilha +3V3 | coluna 22, linha i |
| Alimentação | G (baixo) → trilha GND de baixo | coluna 21, linha j |
| Botão 1 | PB12 (coluna 3, linha i) → nó do botão | coluna 26, linha g |
| Botão 1 | pernas do botão (atravessa o vão) | colunas 26 e 28, linhas e e f |
| Botão 1 | 10 kΩ do nó para a trilha +3V3 | coluna 26, linha j |
| Botão 1 | fio para a trilha GND | coluna 28, linha j |
| Botão 2 | PB13 (coluna 4, linha i) → nó do botão | coluna 32, linha g |
| Botão 2 | pernas do botão (atravessa o vão) | colunas 32 e 34, linhas e e f |
| Botão 2 | 10 kΩ do nó para a trilha +3V3 | coluna 32, linha j |
| Botão 2 | fio para a trilha GND | coluna 34, linha j |
| Buzzer | PB0 (coluna 16, linha b) → fio | coluna 40, linha b |
| Buzzer | 1 kΩ da coluna 40 para a base do BC337 | coluna 40, linha e → coluna 44, linha e |
| Buzzer | BC337: C, B e E | colunas 43, 44 e 45, linha c |
| Buzzer | 10 kΩ da base para o GND | coluna 44, linha d → coluna 48, linha d |
| Buzzer | fios para a trilha GND de cima | colunas 45 e 48, linha a |
| Buzzer | buzzer: **−** no coletor, **+** na trilha +5V | coluna 43, linha a |
| Buzzer | 1N4148: ânodo no coletor, faixa (cátodo) na trilha +5V | coluna 43, linha b |
| LED verde | PB14 (coluna 5, linha j) → fio | coluna 52, linha e |
| LED verde | 330 Ω | coluna 52, linha c → coluna 55, linha c |
| LED verde | perna longa (ânodo) no resistor, curta (cátodo) no GND | coluna 55, linha a |
| LED vermelho | PB15 (coluna 6, linha j) → fio | coluna 58, linha e |
| LED vermelho | 330 Ω | coluna 58, linha c → coluna 61, linha c |
| LED vermelho | perna longa (ânodo) no resistor, curta (cátodo) no GND | coluna 61, linha a |
| UART | PA2 (coluna 10, linha a) → RX do adaptador | coluna 10, linha a |
| UART | PA3 (coluna 11, linha a) ← TX do adaptador | coluna 11, linha a |
| I2C | PB6 (SCL): AHT20 e OLED | coluna 16, linhas j (AHT20) e i (OLED) |
| I2C | PB7 (SDA): AHT20 e OLED | coluna 17, linhas j (AHT20) e i (OLED) |

### 6.2 Mapa de pinos da Blackpill

Cada fio sai de um pino da Blackpill para o bloco indicado. Os demais pinos não são usados. **Confira os nomes impressos na sua placa** antes de ligar: a ordem dos pinos é a da WeAct Blackpill, e a posição dos furos acima assume o USB-C à esquerda.

| Pino | Função | Vai para |
|---|---|---|
| PB12 | GPIO, entrada | Botão 1 (+1 °C) |
| PB13 | GPIO, entrada | Botão 2 (−1 °C) |
| PB14 | GPIO, saída | LED verde |
| PB15 | GPIO, saída | LED vermelho |
| PB0 | GPIO, saída | Base do BC337, por 1 kΩ (buzzer) |
| PB6 | I2C1 SCL | SCL do AHT20 e do OLED |
| PB7 | I2C1 SDA | SDA do AHT20 e do OLED |
| PA2 | USART2 TX | RX do adaptador USB-serial |
| PA3 | USART2 RX | TX do adaptador USB-serial |
| 5V | Alimentação | Trilha +5V (só o buzzer) |
| 3V3 | Alimentação | Trilha +3V3 |
| G | Terra | Trilhas GND |
| SWDIO, SWCLK, GND | Gravação e depuração | ST-LINK (conector da ponta da placa) |

### 6.3 Trilhas de alimentação da protoboard

- Use as trilhas de **um lado** como `+3V3` e `GND`: sensor, display e pull-ups dos botões.
- Use as trilhas do **outro lado** como `+5V` e `GND`: só o buzzer.
- Ligue as duas trilhas de GND entre si com um fio. Todo GND do circuito precisa ser o mesmo.
- Marque as trilhas com fita ou caneta. Ligar algo no 5 V achando que é 3,3 V é o erro mais comum.

### 6.4 Cada bloco do circuito

#### Botão (monte 2)

```
+3V3 ──[10 kΩ]──┬──── PB12   (o segundo botão é igual, em PB13)
                │
             [botão]
                │
               GND
```

Solto, o pino lê HIGH; apertado, lê LOW. O debounce é feito no firmware, por isso não há capacitor. O botão tem 4 pernas ligadas duas a duas: coloque-o atravessando o vão do meio da protoboard.

#### LEDs verde e vermelho

```
PB14 ──[330 Ω]──►|── GND    (LED verde)
PB15 ──[330 Ω]──►|── GND    (LED vermelho)
```

A perna mais comprida do LED (ânodo) fica do lado do resistor; a mais curta (cátodo) vai no GND.

#### Buzzer com BC337

```
                  +5V
          ┌────────┴────────┐
      buzzer (+)       1N4148 (faixa no +5V)
          └────────┬────────┘
                   │
                   C
 PB0 ──[1 kΩ]──┬── B     BC337 (NPN)
               │   E
            [10 kΩ]│
               │   │
              GND GND
```

Com a face plana do BC337 virada para você, as pernas costumam ser C, B, E da esquerda para a direita; confirme no datasheet antes de ligar. O **+** do buzzer vai no +5V, e o diodo 1N4148 fica em paralelo com o buzzer, com a faixa no +5V.

#### Sensor e display no I2C

| Linha | AHT20 | OLED SSD1306 |
|---|---|---|
| +3V3 | VCC | VCC |
| GND | GND | GND |
| PB6 | SCL | SCL |
| PB7 | SDA | SDA |

**A ordem dos pinos muda de um módulo para outro** (muitos OLEDs começam por GND). Ligue pelo nome escrito no módulo, não pela posição. Os módulos costumam ter pull-ups próprios; se o I2C não responder, acrescente 4,7 kΩ do SCL e do SDA para o +3V3.

#### Adaptador USB-serial

- Coloque o jumper do adaptador em **3,3 V**, se ele tiver.
- `PA2` (TX da Blackpill) → `RX` do adaptador.
- `PA3` (RX da Blackpill) ← `TX` do adaptador.
- `GND` do adaptador → trilha GND.
- Não ligue o pino de 5 V nem o de 3,3 V do adaptador: a Blackpill já é alimentada pelo USB-C.

#### ST-LINK (gravação)

- Ligue `SWDIO`, `SWCLK` e `GND` no conector da ponta da Blackpill.
- Se a placa já está no USB-C, deixe o fio de 3,3 V do ST-LINK desligado, para não ter duas fontes no mesmo ponto.

### 6.5 Lista de componentes da protoboard

Atualizada com as escolhas do protótipo: sem capacitores nos botões, com debounce no firmware.

| Qtd | Componente | Onde entra |
|---|---|---|
| 1 | Blackpill STM32F411 | Microcontrolador |
| 1 | ST-LINK V2 | Gravação e GDB |
| 1 | Cabo USB-C | Alimenta a Blackpill |
| 1 | Protoboard de 830 furos | Montagem |
| 1 | Módulo AHT20 | Sensor de temperatura e umidade (I2C) |
| 1 | Display OLED 0,96" SSD1306, versão I2C de 4 pinos | Tela |
| 1 | Adaptador USB-serial (CH340 ou CP2102) | UART com o PC |
| 2 | Botão táctil 6×6 mm | Ajuste do limite |
| 1 | LED verde 5 mm | Estado normal |
| 1 | LED vermelho 5 mm | Alarme |
| 1 | Buzzer ativo 5 V | Alarme sonoro |
| 1 | Transistor BC337 | Liga o buzzer |
| 1 | Diodo 1N4148 | Proteção do transistor contra o pico do buzzer |
| 3 | Resistor 10 kΩ | Pull-up dos 2 botões e base do transistor |
| 2 | Resistor 330 Ω | LEDs |
| 1 | Resistor 1 kΩ | Base do transistor |
| 2 | Resistor 4,7 kΩ (reserva) | Pull-up do I2C, só se os módulos não tiverem |
| — | Jumpers macho-macho e macho-fêmea | Ligações |

Só na placa-base, não na protoboard: regulador AP2112K, diodo 1N5817, fusível PTC, borne e capacitores de 10 µF do regulador.

### 6.6 Lista de fios

Para conferir um por um depois de montar.

| De | Para | Bloco |
|---|---|---|
| 3V3 (Blackpill) | trilha +3V3 | Alimentação |
| 5V (Blackpill) | trilha +5V | Alimentação |
| G (Blackpill) | trilhas GND (as duas) | Alimentação |
| PB12 | nó do botão 1 (10 kΩ e botão) | Botão 1 |
| PB13 | nó do botão 2 (10 kΩ e botão) | Botão 2 |
| PB14 | 330 Ω → LED verde → GND | LEDs |
| PB15 | 330 Ω → LED vermelho → GND | LEDs |
| PB0 | 1 kΩ → base do BC337 | Buzzer |
| PB6 | SCL do AHT20 e SCL do OLED | I2C |
| PB7 | SDA do AHT20 e SDA do OLED | I2C |
| PA2 | RX do adaptador USB-serial | UART |
| PA3 | TX do adaptador USB-serial | UART |

### 6.7 Ordem de montagem e teste

Monte um bloco, teste, e só então passe ao próximo. Se algo falhar, você sabe que o problema está no último bloco.

1. **Alimentação:** ligue só a Blackpill e os fios das trilhas. Com o multímetro, meça cerca de 3,3 V na trilha +3V3 e cerca de 5 V na trilha +5V.
2. **LEDs:** grave um firmware que pisca PB14 e PB15.
3. **Botões:** acenda um LED enquanto o botão está apertado.
4. **Buzzer:** ligue PB0 por meio segundo.
5. **I2C:** ligue o AHT20 e confira no analisador lógico se ele responde (ACK) no endereço 0x38. Depois, o OLED em 0x3C.
6. **UART:** envie uma linha de texto e veja no terminal do PC a 115200.

---

## 7. Critérios de sucesso

O projeto é bem-sucedido se passar nos testes abaixo, demonstrados na defesa. A coluna "Situação" é de 12/12/2026; os detalhes e as capturas estão no [relatório](Relatorio/Relatorio.md).

| O que será demonstrado | Como será testado | Resultado esperado | Situação |
|---|---|---|---|
| Leitura do sensor | Comparar com termômetro e higrômetro de referência, lado a lado, por 10 min | Diferença de até 1 °C e até 5 % UR | **Pendente** (sensor lê 28,0 °C e 63,7 % na sala; falta a comparação) |
| Alarme por limite | Aquecer o sensor com a mão ou um secador até passar do limite | LED vermelho e buzzer em até 2 s; volta ao verde abaixo do limite menos 0,5 °C | Histerese **atendida** (alarme de 30,2 a 29,5 °C, OK em 29,4 °C); tempo de reação **pendente** |
| Botões com debounce | Pressionar cada botão 20 vezes | Limite muda exatamente 1 °C por pressionamento, sem contagens duplas | **Atendido** (20 toques, 20 trocas) |
| Barramento I2C | Captura com osciloscópio ou analisador lógico | SCL em 100 kHz (±10 %), ACK em 0x38 e 0x3C | **Atendido** (96,2 a 100 kHz; ACK nos dois endereços) |
| Atualização periódica (timer) | Osciloscópio no I2C e no TX da UART | Uma leitura por segundo (±5 %) | **Pendente** (SysTick a 1000 ms; falta medir) |
| UART com o PC | Terminal serial no PC por 5 min | Uma linha por segundo, sem caracteres corrompidos | **Pendente** (linhas sem erro no PuTTY; falta o teste de 5 min); bit de ≈ 9 µs medido contra 8,68 µs teóricos |
| Botão por interrupção (EXTI) | Breakpoint no GDB na rotina de interrupção | A rotina é chamada a cada pressionamento | **Não implementado** (botões por varredura) |
| Depuração | Sessão com GDB e OpenOCD via SWD | Breakpoint, registradores do I2C1 e do GPIO, variáveis de temperatura | **Pendente** (roteiro na seção 12) |
| Projeto da placa | ERC e DRC no Altium | Sem erros, ou avisos justificados | DRC **atendido** (refeito em 11/12 às 21:25: 0 violações, 0 avisos); ERC com 0 erros segundo o projetista, sem relatório anexo |

## 8. Cronograma

Etapas de 23/11 a 14/12 (2026). Hardware e firmware andam em paralelo até a entrega.

```mermaid
gantt
    dateFormat  YYYY-MM-DD
    axisFormat  %d/%m
    section Todos
    Proposta aprovada            :2026-11-23, 2026-11-25
    Entrega final e defesa       :milestone, 2026-12-14, 0d
    section Kairo
    Compra de componentes        :2026-11-24, 2026-11-28
    Plano de testes e capturas   :2026-11-26, 2026-12-10
    GDB, relatório e README      :2026-12-07, 2026-12-13
    section Bruno
    Esquemático e ERC            :2026-11-24, 2026-11-30
    Layout, DRC e Gerbers        :2026-12-01, 2026-12-08
    section Gabriella
    GPIO, botões e UART          :2026-11-24, 2026-11-30
    I2C, AHT20 e OLED            :2026-12-01, 2026-12-06
    Integração, timer e EXTI     :2026-12-05, 2026-12-10
```

O esquemático e os drivers básicos ficam prontos na primeira semana, para que o layout e o driver I2C avancem juntos na segunda. A terceira semana fica para integração, testes, sessão de depuração e relatório, com um dia de folga antes da entrega.

---

## 9. Custo estimado

O custo estimado é de cerca de **R$ 115**, ou cerca de R$ 40 por integrante. Os valores são aproximados e serão atualizados com os preços reais da compra.

| Item | Custo aproximado |
|---|---|
| Blackpill STM32F411 e gravador ST-LINK | R$ 0 (o grupo já possui) |
| Módulo AHT20 | R$ 20 |
| Display OLED 0,96" SSD1306 | R$ 25 |
| Componentes da placa (LDO, diodos, PTC, transistor, buzzer, LEDs, botões, resistores, capacitores, conectores) | R$ 30 |
| Adaptador USB-serial | R$ 20 |
| Protoboard e jumpers para o protótipo | R$ 20 |
| **Total** | **R$ 115** |

A fabricação da placa não está incluída: o prazo de entrega de fabricantes externos dificilmente cabe até 14/12. O firmware será validado com a Blackpill e os módulos em protoboard, seguindo o mesmo esquemático da placa. O analisador lógico e o osciloscópio usados na validação são os do laboratório, sem custo para o grupo.

---

## 10. Estado atual e pendências

**Funciona:** leitura do AHT20 e exibição no OLED pelo I2C1 (100 kHz), botões com debounce, LEDs, buzzer, histerese de 0,5 °C e uma linha por segundo na UART a 115200 bit/s. Testado em protoboard; a placa não foi fabricada (o prazo de uma fabricante externa não cabe até 14/12).

**Falta fazer:**

- [ ] Comparar o AHT20 com um termômetro e um higrômetro de referência (10 min).
- [ ] Medir no osciloscópio o período de 1 s entre leituras.
- [ ] Teste de 5 min da UART com log no PuTTY.
- [ ] Cronometrar o tempo de reação do alarme (LED e primeiro apito).
- [ ] Sessão de GDB (seção 12) para a defesa.
- [ ] Decidir sobre o EXTI: implementar ou manter o item opcional só com o timer.

**Corrigido no hardware de 11/12 para 12/12** (detalhes na seção 8 do relatório):

- [x] Mapa dos headers: P1 (PB12 a PB15, PB6, PB7) e P2 (5V, PB0, PA3, PA2) agora seguem a ordem real da Blackpill.
- [x] Placa compactada para 68 × 72 mm; DRC refeito (0 violações) e Gerbers e furos regenerados.
- [x] LED vermelho trocado de DS1 para D4 e footprint do D1 ajustado (DO-41).

**Ajustes no hardware, antes de fabricar:**

- [ ] **LEDs:** `LED_VERM` (PB15) ainda alimenta o D3 (verde) e `LED_VERDE` (PB14) alimenta o D4 (vermelho). Trocar as redes ou os rótulos.
- [ ] **Cor do D4:** o BOM usa a mesma peça verde (Würth 151051VS04000) nos dois LEDs; o vermelho precisa de outro código.
- [ ] **Buzzer:** o componente é um transdutor piezo (footprint PKM13EPYH4000), mas o projeto usa buzzer ativo de 5 V. Conferir o espaçamento dos terminais da peça comprada.
- [ ] Relatório de hardware: C1 e C2 estão trocados no texto (no esquemático, C2 é a entrada e C1 a saída do LDO).
- [ ] BOM: links diretos para os itens que ainda apontam para buscas e filtros, e linhas dos módulos e da Blackpill.
- [ ] Anexar o relatório do ERC.

**Ajustes no firmware (sem efeito no funcionamento):** comentários de `board.h` e `time_base.c` ainda citam 16 MHz; o `Makefile` gera `blinky.elf`.

---

## 11. Estrutura do repositório

```
firmware/        código bare-metal e Makefile
  stm32/         drivers de registrador (GPIO, I2C1, USART2, SysTick, RCC)
  bsp/           tabela de pinos e board.h
  hal/           digital_io, botão, serial, AHT20, SSD1306, base de tempo
  app/           aplicação (monitor.c)
Hardware/        projeto do Altium (Monitor_Ambiental.zip): esquemático, layout, Gerbers, BOM, 3D
Relatorio/       Relatorio.md e imagens/ (figuras do relatório)
docs/            mapa-de-pinos.md e evidencias/ (fotos e capturas)
```

---

## 12. Como compilar, gravar e depurar

**Ferramentas:** `arm-none-eabi-gcc`, `make`, OpenOCD e um ST-LINK ligado ao conector SWD da Blackpill.

```bash
cd firmware
make                 # gera blinky.elf e blinky.bin
openocd -f interface/stlink.cfg -f target/stm32f4x.cfg \
        -c "program blinky.elf verify reset exit"
make clean
```

O `make` foi executado com sucesso para este README (6792 bytes de código, 48 de dados e 1080 de BSS); o comando de gravação é o padrão do OpenOCD com ST-LINK. Para ver as linhas da UART, abra a porta serial do adaptador USB-serial a 115200 bit/s, 8N1.

**Depuração com GDB:** em um terminal, `openocd -f interface/stlink.cfg -f target/stm32f4x.cfg`; em outro:

```bash
arm-none-eabi-gdb firmware/blinky.elf     # ou gdb-multiarch
(gdb) target extended-remote :3333
(gdb) monitor reset halt
(gdb) load
(gdb) break aht20_ler_resultado
(gdb) continue
(gdb) finish
(gdb) print g_temp          # em décimos: 253 = 25,3 °C
(gdb) x/wx 0x40005404       # I2C1_CR2, esperado 0x19
(gdb) x/wx 0x4000541c       # I2C1_CCR, esperado 0x7D
(gdb) x/wx 0x40020410       # GPIOB_IDR (botões em PB12 e PB13)
```

A tabela completa de registradores e valores esperados está no apêndice A do relatório.

