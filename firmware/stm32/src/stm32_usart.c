/****************************************************************************
 * stm32/src/stm32_usart.c
 *
 *   Driver da USART2 por registradores: so o necessario para enviar texto.
 *
 ****************************************************************************/

#include "stm32_gpio.h"
#include "stm32_usart.h"
#include "stm32f411_rcc.h"
#include "stm32f411_usart.h"

#define getreg32(a)     (*(volatile uint32_t *)(a))
#define putreg32(v,a)   (*(volatile uint32_t *)(a) = v)

void stm32_usart2_init(uint32_t brr)
{
  uint32_t regval;

  /* 1. Liga o clock da USART2 (barramento APB1) */

  regval  = getreg32(STM32_RCC_APB1ENR);
  regval |= RCC_APB1ENR_USART2EN;
  putreg32(regval, STM32_RCC_APB1ENR);
  (void)getreg32(STM32_RCC_APB1ENR);

  /* 2. Entrega os pinos PA2 (TX) e PA3 (RX) para a USART2: funcao AF7 */

  stm32_gpio_config(GPIO_PORTA | GPIO_PIN2 | GPIO_ALT | GPIO_AF7 |
                    GPIO_PUSHPULL | GPIO_FLOAT);
  stm32_gpio_config(GPIO_PORTA | GPIO_PIN3 | GPIO_ALT | GPIO_AF7 |
                    GPIO_PULLUP);

  /* 3. Velocidade (baud rate) e liga a USART com transmissao e recepcao */

  putreg32(brr, STM32_USART2_BRR);
  putreg32(USART_CR1_UE | USART_CR1_TE | USART_CR1_RE, STM32_USART2_CR1);
}

void stm32_usart2_putc(char c)
{
  /* Espera o registrador de envio ficar vazio (TXE = 1) e envia o byte */

  while ((getreg32(STM32_USART2_SR) & USART_SR_TXE) == 0)
    {
    }

  putreg32((uint32_t)c, STM32_USART2_DR);
}