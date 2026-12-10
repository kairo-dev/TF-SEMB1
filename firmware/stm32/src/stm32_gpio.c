/****************************************************************************
 * stm32/src/stm32_gpio.h
 *
 *   Authors: Daniel P. Carvalho <daniel.carvalho@ufu.br>
 *   Copyright (C) 2021 Daniel P. Carvalho. All rights reserved.
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include "stm32_gpio.h"
#include "stm32f411_rcc.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

#define getreg32(a)     (*(volatile uint32_t *)(a))
#define putreg32(v,a)   (*(volatile uint32_t *)(a) = v)

static uint32_t g_gpiobase[] =
{
  0x40020000, 0x40020400, 0x40020800, 0x40020C00,
  0x40021000, 0         , 0         , 0x40021C00
};

#define STM32_NPORTS    (sizeof(g_gpiobase) / sizeof(g_gpiobase[0]))

/****************************************************************************
 * Private Functions
 ****************************************************************************/

/****************************************************************************
 * Name: stm32_gpio_enable_clock
 *
 * Description:
 *   Habilita o clock da porta GPIO no registrador RCC_AHB1ENR. Sem clock,
 *   os registradores da porta nao respondem a escrita.
 *
 ****************************************************************************/

static void stm32_gpio_enable_clock(uint32_t port)
{
  uint32_t regval;

  regval = getreg32(STM32_RCC_AHB1ENR);

  /* Se o clock ja esta habilitado, nao ha nada a fazer */

  if ((regval & RCC_AHB1ENR_GPIOEN(port)) != 0)
    {
      return;
    }

  regval |= RCC_AHB1ENR_GPIOEN(port);
  putreg32(regval, STM32_RCC_AHB1ENR);

  /* Leitura extra: garante que o clock ja esta ativo antes do primeiro
   * acesso aos registradores da porta (errata sheet do STM32F411:
   * "Delay after an RCC peripheral clock enabling") */

  (void)getreg32(STM32_RCC_AHB1ENR);
}

/****************************************************************************
 * Public Functions
 ****************************************************************************/

bool stm32_gpio_read(uint32_t pinset)
{
  uint32_t pin;
  uint32_t port;
  uint32_t regval;
  uint32_t base_address;

  int pin_mode;
  int pin_value;

  pin = (pinset & GPIO_PIN_MASK) >> GPIO_PIN_SHIFT;
  port = (pinset & GPIO_PORT_MASK) >> GPIO_PORT_SHIFT;

  base_address = g_gpiobase[port];

  regval = getreg32(base_address + STM32_GPIO_MODER_OFFSET);

  pin_mode = (regval & GPIO_MODER_MASK(pin)) >> GPIO_MODER_SHIFT(pin);
  if (pin_mode == GPIO_MODER_INPUT)
    {
      regval = getreg32(base_address + STM32_GPIO_IDR_OFFSET);
      pin_value = regval & (1 << pin);

    }
  else if (pin_mode == GPIO_MODER_OUTPUT)
    {
      regval = getreg32(base_address + STM32_GPIO_ODR_OFFSET);
      pin_value = regval & (1 << pin);
    }
  else
    {
      return false;
    }

  return pin_value != 0 ? true : false;
}

void stm32_gpio_write(uint32_t pinset, bool value)
{
  uint32_t pin;
  uint32_t port;
  uint32_t regval;
  uint32_t base_address;

  int pin_mode;

  pin = (pinset & GPIO_PIN_MASK) >> GPIO_PIN_SHIFT;
  port = (pinset & GPIO_PORT_MASK) >> GPIO_PORT_SHIFT;

  base_address = g_gpiobase[port];

  regval = getreg32(base_address + STM32_GPIO_MODER_OFFSET);

  pin_mode = (regval & GPIO_MODER_MASK(pin)) >> GPIO_MODER_SHIFT(pin);
  if (pin_mode == GPIO_MODER_OUTPUT)
    {
      regval = getreg32(base_address + STM32_GPIO_ODR_OFFSET);
      if (value == true)
        {
          regval |= (1 << pin);
        }
      else
        {
          regval &= ~(1 << pin);
        }

      putreg32(regval, base_address + STM32_GPIO_ODR_OFFSET);
    }
}

int stm32_gpio_config(uint32_t configset)
{
  uint32_t pin;
  uint32_t port;
  uint32_t regval;

  uint32_t pin_mode;
  uint32_t pin_setting;
  uint32_t base_address;

  pin = (configset & GPIO_PIN_MASK) >> GPIO_PIN_SHIFT;
  port = (configset & GPIO_PORT_MASK) >> GPIO_PORT_SHIFT;

  /* Testes de verificacao de consistencia */

  /* Verifica se o microcontrolador possui a porta especificada */

  if (port >= STM32_NPORTS || g_gpiobase[port] == 0)
    {
      return -1;
    }

  //TODO: Desabilitar interrupcoes

  base_address = g_gpiobase[port];

  /* Habilita o clock da porta antes de tocar nos seus registradores */

  stm32_gpio_enable_clock(port);

  /* Configurar pin mode */

  switch (configset & GPIO_MODE_MASK)
    {
      case GPIO_INPUT:
        pin_mode = GPIO_MODER_INPUT;
        break;

      case GPIO_OUTPUT:
        pin_mode = GPIO_MODER_OUTPUT;
        break;
      
      case GPIO_ALT:
        pin_mode = GPIO_MODER_ALT;
        break;

      case GPIO_ANALOG:     /* Nao suportado */
        return -1;
        break;

      default:
        return -1;
        break;
    }

    /* Funcao alternativa: escolhe o periferico (AF0 a AF15) antes de mudar o
   * modo do pino. Pinos 0 a 7 ficam no AFRL, pinos 8 a 15 no AFRH. */

  if (pin_mode == GPIO_MODER_ALT)
    {
      uint32_t af = (configset & GPIO_AF_MASK) >> GPIO_AF_SHIFT;
      uint32_t afr_offset = (pin < 8) ? STM32_GPIO_AFRL_OFFSET
                                         : STM32_GPIO_AFRH_OFFSET;

      regval = getreg32(base_address + afr_offset);
      regval &= ~GPIO_AFR_MASK(pin);
      regval |= (af << GPIO_AFR_SHIFT(pin));
      putreg32(regval, base_address + afr_offset);
    }

  regval = getreg32(base_address + STM32_GPIO_MODER_OFFSET);
  regval &= ~GPIO_MODER_MASK(pin);
  regval |= ((uint32_t)pin_mode << GPIO_MODER_SHIFT(pin));
  putreg32(regval, base_address + STM32_GPIO_MODER_OFFSET);

  /* Configura tipo da saida PP/OD */
  regval = getreg32(base_address + STM32_GPIO_OTYPER_OFFSET);
  pin_setting = GPIO_OTYPER_OD << GPIO_OT_SHIFT(pin);

  if ((pin_mode == GPIO_MODER_OUTPUT || pin_mode == GPIO_MODER_ALT) &&
      (configset & GPIO_OPENDRAIN) != 0)
    {
      regval |= pin_setting; 
    }
  else
    {
      regval &= ~pin_setting;
    }
  putreg32(regval, base_address + STM32_GPIO_OTYPER_OFFSET);  

  /* Configura resistores de Pull-up/Pull-down */

  if (pin_mode != GPIO_MODER_ANALOG)
    {
      switch (configset & GPIO_PUPD_MASK)
        {
      
          default:
          case GPIO_FLOAT:    /* No pull-up, pull-down */
            pin_setting = GPIO_PUPDR_NONE;
            break;
      
          case GPIO_PULLUP:
            pin_setting = GPIO_PUPDR_PULLUP;
            break;
      
          case GPIO_PULLDOWN:
            pin_setting = GPIO_PUPDR_PULLDOWN;
            break;
      
      }
    }
  regval = getreg32(base_address + STM32_GPIO_PUPDR_OFFSET);
  regval &= ~GPIO_PUPDR_MASK(pin);
  regval |= ((uint32_t)pin_setting << GPIO_PUPDR_SHIFT(pin));
  putreg32(regval, base_address + STM32_GPIO_PUPDR_OFFSET);

  return 0;
}
