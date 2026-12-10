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

#define BOARD_SYSCLK_FREQUENCY  25000000U   /* cristal externo (HSE) */

/* Pinos do projeto (numeros da tabela do bsp_gpio.c) */

#define PIN_BOTAO_1       16   /* PB12: aumenta o limite */
#define PIN_BOTAO_2       17   /* PB13: diminui o limite */
#define PIN_LED_VERDE     18   /* PB14 */
#define PIN_LED_VERMELHO  19   /* PB15 */
#define PIN_BUZZER        20   /* PB0  */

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