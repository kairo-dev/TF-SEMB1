/****************************************************************************
 * app/src/blinky.c
 *
 *   Teste do display OLED: escreve tres linhas na tela.
 *
 ****************************************************************************/

#include "arduino.h"
#include "board.h"
#include "serial.h"
#include "stm32_i2c.h"
#include "ssd1306.h"

void setup(void)
{
  pinMode(PIN_LED_VERDE, OUTPUT);
  pinMode(PIN_LED_VERMELHO, OUTPUT);

  serial_begin(115200);
  stm32_i2c1_init(BOARD_SYSCLK_FREQUENCY);

  if (ssd1306_init() < 0)
    {
      serial_print("Display NAO respondeu\n");
      digitalWrite(PIN_LED_VERMELHO, HIGH);
      return;
    }

  serial_print("Display ok\n");
  digitalWrite(PIN_LED_VERDE, HIGH);

  ssd1306_escrever(0, 0, "OLA, MUNDO!", 1);
  ssd1306_escrever(0, 16, "25.3 C", 2);
  ssd1306_escrever(0, 40, "Teste do display", 1);
  ssd1306_atualizar();
}

void loop(void)
{
}