/****************************************************************************
 * stm32/inc/stm32_usart.h
 *
 *   Driver da USART2 (PA2 = TX, PA3 = RX).
 *
 ****************************************************************************/

#ifndef __STM32_USART_H
#define __STM32_USART_H

#include <stdint.h>

void stm32_usart2_init(uint32_t brr);
void stm32_usart2_putc(char c);

#endif /* __STM32_USART_H */