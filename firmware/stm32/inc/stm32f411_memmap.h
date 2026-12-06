/****************************************************************************
 * stm32f411_memmap.h
 *
 *   Authors: Daniel P. Carvalho <daniel.carvalho@ufu.br>
 *   Copyright (C) 2021 Daniel P. Carvalho. All rights reserved.
 *
 ****************************************************************************/

#ifndef __STM32F411_MEMMAP_H
#define __STM32F411_MEMMAP_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* APB1 Base Addresses ******************************************************/

#define STM32_TIM2_BASE      0x40000000
#define STM32_TIM3_BASE      0x40000400
#define STM32_TIM4_BASE      0x40000800
#define STM32_TIM5_BASE      0x40000c00

/* AHB1 Base Addresses ******************************************************/

#define STM32_GPIOC_BASE     0x40020800

#define STM32_RCC_BASE       0x40023800

#endif /* __STM32F411_MEMMAP_H */