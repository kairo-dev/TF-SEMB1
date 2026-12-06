/****************************************************************************
 * blinky.c
 *
 *   Copyright (C) 2021 Daniel P. Carvalho. All rights reserved.
 *   Authors: Daniel P. Carvalho <daniel.carvalho@ufu.br>
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include "arduino.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

#define LED_PIN   0       /* D0 = PC13 na Blackpill (ver bsp/src/bsp_gpio.c) */

/****************************************************************************
 * Public Functions
 ****************************************************************************/

void setup(void)
{
  /* Configura o pino do LED como saida. O driver habilita sozinho o clock
   * da porta C; a aplicacao nao precisa mais conhecer o RCC. */

  pinMode(LED_PIN, OUTPUT);
}

void loop(void)
{
  /* Liga LED (o LED da Blackpill acende em nivel baixo) */

  digitalWrite(LED_PIN, LOW);

  /* Espera 500 ms */

  delay(500);

  /* Desliga LED */

  digitalWrite(LED_PIN, HIGH);

  /* Espera 500 ms */

  delay(500);
}
