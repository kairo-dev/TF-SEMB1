# Mapa de pinos — Monitor Ambiental de Temperatura e Umidade

Blackpill STM32F411CEU6 · Sistemas Embarcados I — FEELT/UFU

| Pino | Função | Tipo | Nível lógico | Ligação / conector |
|---|---|---|---|---|
| PB12 | Botão 1 (aumenta o limite) | Entrada | 3,3 V; apertado = 0 | Pull-up de 10 kΩ para 3V3; botão para GND |
| PB13 | Botão 2 (diminui o limite) | Entrada | 3,3 V; apertado = 0 | Pull-up de 10 kΩ para 3V3; botão para GND |
| PB14 | LED verde | Saída push-pull | 3,3 V; aceso = 1 | Resistor de 330 Ω, LED para GND |
| PB15 | LED vermelho | Saída push-pull | 3,3 V; aceso = 1 | Resistor de 330 Ω, LED para GND |
| PB0 | Buzzer | Saída push-pull | 3,3 V; apita = 1 | 1 kΩ até a base do BC337; 10 kΩ da base para GND; buzzer de 5 V no coletor, com 1N4148 em paralelo |
| PB6 | I2C1 SCL | Função alternativa (AF4), open-drain | 3,3 V | Conector I2C (3V3, GND, SCL, SDA): AHT20 e OLED; pull-up de 4,7 kΩ para 3V3 |
| PB7 | I2C1 SDA | Função alternativa (AF4), open-drain | 3,3 V | Conector I2C (3V3, GND, SCL, SDA) |
| PA2 | USART2 TX | Função alternativa (AF7) | 3,3 V | Conector UART (TX, RX, GND): vai no RX do adaptador |
| PA3 | USART2 RX | Função alternativa (AF7) | 3,3 V | Conector UART: vem do TX do adaptador |
| PA13 / PA14 | SWDIO / SWCLK | Gravação e depuração | 3,3 V | Conector SWD da própria Blackpill (ST-LINK) |
| 5V / 3V3 / G | Alimentação | — | — | 5 V para o buzzer; 3,3 V para botões, sensor, display e pull-ups |

## Pontos para conferir no esquemático

1. Os botões ficaram sem os capacitores de 100 nF: o debounce é feito no firmware.
2. Há um resistor de 10 kΩ entre a base do BC337 e o GND, para o buzzer ficar desligado enquanto o pino ainda não foi configurado.
3. PB6 e PB7 são do I2C e não podem ser usados para mais nada.
4. Pinos que a própria Blackpill já usa e que não devem ser ligados na placa-base: PC13 (LED da placa), PA0 (botão KEY), PA11/PA12 (USB), PA13/PA14 (gravação), PC14/PC15 e PH0/PH1 (cristais).