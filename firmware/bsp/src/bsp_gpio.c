/****************************************************************************
 * bsp/src/bsp_gpio.c
 *
 *   Authors: Daniel Pereira de Carvalho <daniel.carvalho@ufu.br>
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <stdint.h>

#include "board.h"

#include "stm32_gpio.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

#define MAX_DIGITAL_IO  21

/****************************************************************************
 * Private Data
 ****************************************************************************/

/* Board pin definitions ****************************************************/

static const int digitalPins[MAX_DIGITAL_IO] =
{
  GPIO_PORTC | GPIO_PIN13, /* D0 - Not compatible with Arduino */
  GPIO_PORTA | GPIO_PIN0,  /* D1 - Not compatible with Arduino*/
  GPIO_PORTA | GPIO_PIN10, /* D2 */
  GPIO_PORTB | GPIO_PIN3,  /* D3 */
  GPIO_PORTB | GPIO_PIN5,  /* D4 */
  GPIO_PORTB | GPIO_PIN4,  /* D5 */
  GPIO_PORTB | GPIO_PIN10, /* D6 */
  GPIO_PORTA | GPIO_PIN8,  /* D7 */
  GPIO_PORTA | GPIO_PIN9,  /* D8 */
  0,                       /* D9 */
  GPIO_PORTB | GPIO_PIN6,  /* D10 */
  GPIO_PORTA | GPIO_PIN7,  /* D11 */
  GPIO_PORTA | GPIO_PIN6,  /* D12 */
  GPIO_PORTA | GPIO_PIN5,  /* D13 */
  GPIO_PORTB | GPIO_PIN9,  /* D14 */
    GPIO_PORTB | GPIO_PIN8,  /* D15 */
  GPIO_PORTB | GPIO_PIN12, /* D16 - botao 1 */
  GPIO_PORTB | GPIO_PIN13, /* D17 - botao 2 */
  GPIO_PORTB | GPIO_PIN14, /* D18 - LED verde */
  GPIO_PORTB | GPIO_PIN15, /* D19 - LED vermelho */
  GPIO_PORTB | GPIO_PIN0   /* D20 - buzzer */
};

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: pinMap   
 ****************************************************************************/

int pinMap(int pin, uint32_t *pinset)
{
  if ((pin < 0) || (pin >= MAX_DIGITAL_IO))
    {
      return -1;
    }

  *pinset = digitalPins[pin];
  
  return 0;
}
