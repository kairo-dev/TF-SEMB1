/****************************************************************************
 * stm32/src/stm32_rcc.c
 *
 *   Troca o clock do sistema do oscilador interno (HSI, 16 MHz) para o
 *   cristal externo da Blackpill (HSE, 25 MHz), que e bem mais preciso.
 *
 ****************************************************************************/

#include <stdint.h>

#include "stm32_rcc.h"
#include "stm32f411_rcc.h"

#define getreg32(a)     (*(volatile uint32_t *)(a))
#define putreg32(v,a)   (*(volatile uint32_t *)(a) = v)

#define HSE_TIMEOUT     100000U   /* voltas de espera pelo cristal */

int stm32_rcc_use_hse(void)
{
  uint32_t regval;
  uint32_t timeout;

  /* 1. Liga o cristal externo e espera ele estabilizar (HSERDY = 1) */

  regval  = getreg32(STM32_RCC_CR);
  regval |= RCC_CR_HSEON;
  putreg32(regval, STM32_RCC_CR);

  for (timeout = 0; (getreg32(STM32_RCC_CR) & RCC_CR_HSERDY) == 0; timeout++)
    {
      if (timeout >= HSE_TIMEOUT)
        {
          return -1;      /* cristal nao respondeu: continua no HSI */
        }
    }

  /* 2. Escolhe o HSE como clock do sistema (campo SW do CFGR) */

  regval  = getreg32(STM32_RCC_CFGR);
  regval &= ~RCC_CFGR_SW_MASK;
  regval |= RCC_CFGR_SW_HSE;
  putreg32(regval, STM32_RCC_CFGR);

  /* 3. Espera a troca acontecer de verdade (campo SWS do CFGR) */

  while ((getreg32(STM32_RCC_CFGR) & RCC_CFGR_SWS_MASK) != RCC_CFGR_SWS_HSE)
    {
    }

  return 0;
}