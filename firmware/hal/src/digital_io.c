/****************************************************************************
 * hal/src/digital_io.c
 *
 *   Authors: Daniel Pereira de Carvalho <daniel.carvalho@ufu.br>
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include "board.h"

#include "stm32_gpio.h"
#include "digital_io.h"

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: digitalRead   
 ****************************************************************************/

int digitalRead(int pin)
{
  uint32_t pinset;
  bool value;

  if (pinMap(pin, &pinset) != 0)
    {
      return LOW;
    }

  value = stm32_gpio_read(pinset);
  return value == true ? HIGH : LOW;
}

/****************************************************************************
 * Name: digitalWrite   
 ****************************************************************************/

void digitalWrite(int pin, int value)
{
  uint32_t pinset;

  if (pinMap(pin, &pinset) != 0)
    {
      return;
    }
  
  stm32_gpio_write(pinset, (bool)value);  
}

/****************************************************************************
 * Name: pinMode   
 ****************************************************************************/

void pinMode(int pin, int mode)
{
  uint32_t pinset;
  uint32_t configset;

  if (pinMap(pin, &pinset) != 0)
    {
      return;
    }

  /* Traduz o modo do Arduino para a configuracao do driver STM32 */

  switch (mode)
    {
      case OUTPUT:
        configset = pinset | GPIO_OUTPUT | GPIO_PUSHPULL | GPIO_FLOAT;
        break;

      case INPUT_PULLUP:
        configset = pinset | GPIO_INPUT | GPIO_PULLUP;
        break;

      case INPUT:
      default:
        configset = pinset | GPIO_INPUT | GPIO_FLOAT;
        break;
    }

  stm32_gpio_config(configset);
}