/****************************************************************************
 * stm32/inc/stm32_systick.h
 *
 *   Driver do temporizador SysTick (codigo nao portavel).
 *
 ****************************************************************************/

#ifndef __STM32_INC_STM32_SYSTICK_H
#define __STM32_INC_STM32_SYSTICK_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <stdint.h>

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: stm32_systick_init
 *
 * Description:
 *   Configura o SysTick para gerar uma interrupcao a cada 'ticks' ciclos
 *   do clock do processador. Exemplo: com clock de 16 MHz, ticks = 16000
 *   gera uma interrupcao a cada 1 ms.
 *
 * Params:
 *   ticks: numero de ciclos entre interrupcoes (1 a 2^24).
 *
 * Return:
 *   0 em caso de sucesso, -1 se 'ticks' nao cabe no contador de 24 bits.
 *
 ****************************************************************************/

int stm32_systick_init(uint32_t ticks);

/****************************************************************************
 * Name: stm32_systick_get_count
 *
 * Description:
 *   Retorna quantas interrupcoes do SysTick ocorreram desde a
 *   inicializacao.
 *
 ****************************************************************************/

uint32_t stm32_systick_get_count(void);

#endif /* __STM32_INC_STM32_SYSTICK_H */
