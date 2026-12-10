/****************************************************************************
 * app/src/blinky.c
 *
 *   Teste da UART: "ola" a cada 1 s e um aviso a cada toque de botao.
 *
 ****************************************************************************/

#include "arduino.h"
#include "board.h"
#include "botao.h"
#include "serial.h"

static botao_t  g_botao1;
static botao_t  g_botao2;
static uint32_t g_t_ola = 0;
static int32_t  g_contador = 0;

void setup(void)
{
  pinMode(PIN_LED_VERDE, OUTPUT);
  pinMode(PIN_LED_VERMELHO, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);

  botao_init(&g_botao1, PIN_BOTAO_1);
  botao_init(&g_botao2, PIN_BOTAO_2);

  serial_begin(115200);
  serial_print("Monitor Ambiental: UART funcionando\n");
}

void loop(void)
{
  if (millis() - g_t_ola >= 1000)
    {
      g_t_ola = millis();
      serial_print("ola ");
      serial_print_int(g_contador++);
      serial_print("\n");
    }

  if (botao_apertou(&g_botao1))
    {
      serial_print("botao 1\n");
    }

  if (botao_apertou(&g_botao2))
    {
      serial_print("botao 2\n");
    }
}