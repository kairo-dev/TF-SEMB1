/****************************************************************************
 * stm32/inc/stm32f411_usart.h
 *
 *   Registradores da USART2 do STM32F411 (RM0383, secao 19).
 *
 ****************************************************************************/

#ifndef __STM32F411_USART_H
#define __STM32F411_USART_H

#define STM32_USART2_BASE      0x40004400

/* Register Offsets *********************************************************/

#define STM32_USART_SR_OFFSET  0x0000  /* Status register        */
#define STM32_USART_DR_OFFSET  0x0004  /* Data register          */
#define STM32_USART_BRR_OFFSET 0x0008  /* Baud rate register     */
#define STM32_USART_CR1_OFFSET 0x000c  /* Control register 1     */

/* Register Addresses *******************************************************/

#define STM32_USART2_SR        (STM32_USART2_BASE + STM32_USART_SR_OFFSET)
#define STM32_USART2_DR        (STM32_USART2_BASE + STM32_USART_DR_OFFSET)
#define STM32_USART2_BRR       (STM32_USART2_BASE + STM32_USART_BRR_OFFSET)
#define STM32_USART2_CR1       (STM32_USART2_BASE + STM32_USART_CR1_OFFSET)

/* Bits *********************************************************************/

#define USART_SR_TXE           (1 << 7)   /* Registro de envio vazio     */
#define USART_CR1_RE           (1 << 2)   /* Habilita a recepcao         */
#define USART_CR1_TE           (1 << 3)   /* Habilita a transmissao      */
#define USART_CR1_UE           (1 << 13)  /* Liga a USART                */

#endif /* __STM32F411_USART_H */