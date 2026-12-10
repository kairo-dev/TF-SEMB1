/****************************************************************************
 * app/src/blinky.c
 *
 *   Teste dos pinos do projeto: botoes, LEDs e buzzer.
 *
 ****************************************************************************/

#include "arduino.h"
#include "board.h"

void setup(void)
{
  pinMode(PIN_LED_VERDE, OUTPUT);
  pinMode(PIN_LED_VERMELHO, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);

  /* Os botoes tem pull-up externo de 10 kOhm: solto = HIGH, apertado = LOW */

  pinMode(PIN_BOTAO_1, INPUT);
  pinMode(PIN_BOTAO_2, INPUT);
}

void loop(void)
{
  /* Botao 1 apertado acende o LED verde */

  if (digitalRead(PIN_BOTAO_1) == LOW)
    {
      digitalWrite(PIN_LED_VERDE, HIGH);
    }
  else
    {
      digitalWrite(PIN_LED_VERDE, LOW);
    }

  /* Botao 2 apertado acende o LED vermelho e liga o buzzer */

  if (digitalRead(PIN_BOTAO_2) == LOW)
    {
      digitalWrite(PIN_LED_VERMELHO, HIGH);
      digitalWrite(PIN_BUZZER, HIGH);
    }
  else
    {
      digitalWrite(PIN_LED_VERMELHO, LOW);
      digitalWrite(PIN_BUZZER, LOW);
    }
}