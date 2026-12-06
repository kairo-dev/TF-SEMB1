/****************************************************************************
 * hal/src/time_base.c
 *
 *   Base de tempo da HAL: funcoes de tempo no estilo do Arduino.
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <stdint.h>

#include "board.h"

#include "stm32_systick.h"
#include "time_base.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

#define TICK_FREQUENCY_HZ   1000U   /* 1 tick = 1 ms */

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: time_base_init
 ****************************************************************************/

void time_base_init(void)
{
  /* 16 MHz / 1000 = 16000 ciclos por interrupcao = 1 ms */

  stm32_systick_init(BOARD_SYSCLK_FREQUENCY / TICK_FREQUENCY_HZ);
}

/****************************************************************************
 * Name: millis
 ****************************************************************************/

uint32_t millis(void)
{
  return stm32_systick_get_count();
}

/****************************************************************************
 * Name: delay
 ****************************************************************************/

void delay(uint32_t ms)
{
  uint32_t start = millis();

  /* Soma 1 tick para garantir a espera MINIMA pedida: se delay(1) for
   * chamado logo antes de uma interrupcao, o contador avancaria quase
   * imediatamente. A HAL da ST faz o mesmo em HAL_Delay(). */

  if (ms < UINT32_MAX)
    {
      ms++;
    }

  /* A subtracao sem sinal continua correta mesmo quando o contador
   * "da a volta" (passa de 0xFFFFFFFF para 0). */

  while ((millis() - start) < ms)
    {
    }
}
