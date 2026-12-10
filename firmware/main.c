/****************************************************************************
 * main.c
 *
 *   Copyright (C) 2021 Daniel P. Carvalho. All rights reserved.
 *   Authors: Daniel P. Carvalho <daniel.carvalho@ufu.br>
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include "arduino.h"
#include "stm32_rcc.h"

/****************************************************************************
 * Public Functions
 ****************************************************************************/

int main(void)
{
  /* Clock do sistema: cristal externo de 25 MHz (mais preciso que o HSI) */

  stm32_rcc_use_hse();

  /* Inicializacao da HAL (como o init() do Arduino) */

  time_base_init();

  setup();

  while(1)
    {
      loop();
    }

  return 0;
}