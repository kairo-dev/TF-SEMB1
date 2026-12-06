/****************************************************************************
 * stm32f411_rcc.h
 *
 *   Authors: Daniel P. Carvalho <daniel.carvalho@ufu.br>
 *   Copyright (C) 2021 Daniel P. Carvalho. All rights reserved.
 *
 ****************************************************************************/

#ifndef __STM32F411_RCC_H
#define __STM32F411_RCC_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include "stm32f411_memmap.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* Register Offsets *********************************************************/

#define STM32_RCC_CR_OFFSET       0x0000
#define STM32_RCC_AHB1ENR_OFFSET  0x0030

/* Register Addresses *******************************************************/

#define STM32_RCC_CR             (STM32_RCC_BASE+STM32_RCC_CR_OFFSET)
#define STM32_RCC_AHB1ENR        (STM32_RCC_BASE+STM32_RCC_AHB1ENR_OFFSET)

/* RCC clock control register */

#define RCC_CR_HSION           (1 << 0)
#define RCC_CR_HSIRDY          (1 << 1)

#define RCC_CR_HSITRIM_SHIFT   3
#define RCC_CR_HSITRIM         (0x1f << RCC_CR_HSITRIM_SHIFT)

#define RCC_CR_HSICAL_SHIFT    8
#define RCC_CR_HSICAL          (0xff << RCC_CR_HSICAL_SHIFT)

/* AHB1 Peripheral Clock enable register */

#define RCC_AHB1ENR_GPIOAEN    (1 << 0)  /* Bit 0:  IO port A clock enable */
#define RCC_AHB1ENR_GPIOBEN    (1 << 1)  /* Bit 1:  IO port B clock enable */
#define RCC_AHB1ENR_GPIOCEN    (1 << 2)  /* Bit 2:  IO port C clock enable */
#define RCC_AHB1ENR_GPIODEN    (1 << 3)  /* Bit 3:  IO port D clock enable */
#define RCC_AHB1ENR_GPIOEEN    (1 << 4)  /* Bit 4:  IO port E clock enable */
#define RCC_AHB1ENR_GPIOHEN    (1 << 7)  /* Bit 7:  IO port H clock enable */

/* Bit de habilitacao do clock da porta n (0 = A, 1 = B, ..., 7 = H) */
#define RCC_AHB1ENR_GPIOEN(n)  (1 << (n))

#endif /* __STM32F411_RCC_H */