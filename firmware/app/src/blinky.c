/****************************************************************************
 * app/src/blinky.c
 *
 *   Teste do debounce: cada toque inverte um LED.
 *
 ****************************************************************************/

#include "arduino.h"
#include "board.h"
#include "botao.h"

static botao_t g_botao1;
static botao_t g_botao2;

static int g_led_verde    = LOW;
static int g_led_vermelho = LOW;

void setup(void)
{
  pinMode(PIN_LED_VERDE, OUTPUT);
  pinMode(PIN_LED_VERMELHO, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);

  botao_init(&g_botao1, PIN_BOTAO_1);
  botao_init(&g_botao2, PIN_BOTAO_2);
}

void loop(void)
{
  if (botao_apertou(&g_botao1))
    {
      g_led_verde = !g_led_verde;              /* inverte: aceso <-> apagado */
      digitalWrite(PIN_LED_VERDE, g_led_verde);
    }

  if (botao_apertou(&g_botao2))
    {
      g_led_vermelho = !g_led_vermelho;
      digitalWrite(PIN_LED_VERMELHO, g_led_vermelho);
    }
}