/****************************************************************************
 * stm32/inc/stm32f411_systick.h
 *
 *   Registradores do temporizador SysTick do nucleo ARM Cortex-M4.
 *   Referencia: PM0214 (STM32 Cortex-M4 Programming Manual), secao 4.5.
 *
 ****************************************************************************/

#ifndef __STM32F411_SYSTICK_H
#define __STM32F411_SYSTICK_H

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* Register Addresses *******************************************************/

#define STM32_STK_BASE        0xe000e010

#define STM32_STK_CTRL        (STM32_STK_BASE + 0x0000) /* Control and status */
#define STM32_STK_LOAD        (STM32_STK_BASE + 0x0004) /* Reload value */
#define STM32_STK_VAL         (STM32_STK_BASE + 0x0008) /* Current value */
#define STM32_STK_CALIB       (STM32_STK_BASE + 0x000c) /* Calibration value */

/* SysTick control and status register (STK_CTRL) ***************************/

#define STK_CTRL_ENABLE       (1 << 0)  /* Bit 0: Liga o contador */
#define STK_CTRL_TICKINT      (1 << 1)  /* Bit 1: Gera IRQ ao chegar em 0 */
#define STK_CTRL_CLKSOURCE    (1 << 2)  /* Bit 2: 1 = clock do processador */
#define STK_CTRL_COUNTFLAG    (1 << 16) /* Bit 16: Chegou em 0 desde a ultima
                                         * leitura */

/* SysTick reload value register (STK_LOAD) *********************************/

#define STK_LOAD_MASK         0x00ffffff /* O contador tem apenas 24 bits */

#endif /* __STM32F411_SYSTICK_H */
