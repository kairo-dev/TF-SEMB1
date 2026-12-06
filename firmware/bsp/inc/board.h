/****************************************************************************
 * bsp/inc/board.h
 *
 *   Authors: Daniel Pereira de Carvalho <daniel.carvalho@ufu.br>
 *
 ****************************************************************************/

#ifndef __BSP_INC_BOARD_H
#define __BSP_INC_BOARD_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <stdint.h>

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* Clock do sistema (SYSCLK). Apos o reset o STM32F411 roda com o oscilador
 * interno HSI de 16 MHz, e o firmware ainda nao altera essa configuracao. */

#define BOARD_SYSCLK_FREQUENCY  16000000U

/****************************************************************************
 * Public Functions Prototypes
 ****************************************************************************/

/****************************************************************************
 * Name: pinMap
 * 
 * Description:
 * 
 * Params:
 * 
 * Return:
 * 
 * Syntax:
 *   
 ****************************************************************************/
int pinMap(int pin, uint32_t *pinset);

#endif /* __BSP_INC_BOARD_H */