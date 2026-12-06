/****************************************************************************
 * stm32/src/stm32_systick.c
 *
 *   Driver do temporizador SysTick (codigo nao portavel).
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <stdint.h>

#include "stm32_systick.h"
#include "stm32f411_systick.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

#define getreg32(a)     (*(volatile uint32_t *)(a))
#define putreg32(v,a)   (*(volatile uint32_t *)(a) = v)

/****************************************************************************
 * Private Data
 ****************************************************************************/

/* Contador de interrupcoes. E 'volatile' porque e alterado dentro da
 * interrupcao: sem isso o compilador poderia guardar o valor num
 * registrador e o laco do delay() nunca veria a variavel mudar. */

static volatile uint32_t g_systick_count = 0;

/****************************************************************************
 * Interrupt Handlers
 ****************************************************************************/

/****************************************************************************
 * Name: systick_handler
 *
 * Description:
 *   Rotina de tratamento da interrupcao do SysTick. O startup.c declara
 *   esta funcao como 'weak' (apontando para default_handler); ao defini-la
 *   aqui, o linker passa a usar esta versao na tabela de vetores.
 *
 ****************************************************************************/

void systick_handler(void)
{
  g_systick_count++;
}

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: stm32_systick_init
 ****************************************************************************/

int stm32_systick_init(uint32_t ticks)
{
  /* O contador conta de LOAD ate 0, ou seja, LOAD + 1 ciclos por volta */

  if (ticks == 0 || (ticks - 1) > STK_LOAD_MASK)
    {
      return -1;
    }

  /* Desliga o SysTick enquanto configura */

  putreg32(0, STM32_STK_CTRL);

  /* Valor de recarga e zera o valor atual */

  putreg32(ticks - 1, STM32_STK_LOAD);
  putreg32(0, STM32_STK_VAL);

  g_systick_count = 0;

  /* Clock do processador, interrupcao habilitada, contador ligado */

  putreg32(STK_CTRL_CLKSOURCE | STK_CTRL_TICKINT | STK_CTRL_ENABLE,
           STM32_STK_CTRL);

  return 0;
}

/****************************************************************************
 * Name: stm32_systick_get_count
 ****************************************************************************/

uint32_t stm32_systick_get_count(void)
{
  /* Leitura de 32 bits e atomica no Cortex-M4: nao precisa desabilitar
   * interrupcoes para ler o contador. */

  return g_systick_count;
}
