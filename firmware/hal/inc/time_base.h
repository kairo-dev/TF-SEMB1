/****************************************************************************
 * hal/inc/time_base.h
 *
 *   Base de tempo da HAL: funcoes de tempo no estilo do Arduino.
 *
 ****************************************************************************/

#ifndef __HAL_INC_TIME_BASE_H
#define __HAL_INC_TIME_BASE_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <stdint.h>

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: time_base_init
 *
 * Description:
 *   Inicia a base de tempo de 1 ms. Deve ser chamada uma vez, antes de
 *   setup() (o main.c ja faz isso, como o init() do Arduino).
 *
 ****************************************************************************/

void time_base_init(void);

/****************************************************************************
 * Name: millis
 *
 * Description: Returns the number of milliseconds passed since the board
 *              began running the current program. This number will
 *              overflow (go back to zero) after approximately 50 days.
 *
 * Syntax:
 *    time = millis()
 *
 ****************************************************************************/

uint32_t millis(void);

/****************************************************************************
 * Name: delay
 *
 * Description: Pauses the program for the amount of time (in milliseconds)
 *              specified as parameter.
 *
 * Params:
 *   ms: the number of milliseconds to pause.
 *
 * Syntax:
 *    delay(ms)
 *
 ****************************************************************************/

void delay(uint32_t ms);

#endif /* __HAL_INC_TIME_BASE_H */
