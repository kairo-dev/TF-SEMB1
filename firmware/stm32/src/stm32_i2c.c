/****************************************************************************
 * stm32/src/stm32_i2c.c
 *
 *   Driver do I2C1 por registradores, modo mestre, 100 kHz (Standard mode).
 *   Uma transacao: START -> endereco -> ACK -> bytes -> STOP.
 *
 ****************************************************************************/

#include "stm32_gpio.h"
#include "stm32_i2c.h"
#include "stm32f411_i2c.h"
#include "stm32f411_rcc.h"

#define getreg32(a)     (*(volatile uint32_t *)(a))
#define putreg32(v,a)   (*(volatile uint32_t *)(a) = v)

#define I2C_TIMEOUT     50000U    /* voltas de espera antes de desistir */

/* Espera um bit do SR1 ligar. Devolve -1 se veio NACK ou se demorou demais */

static int wait_sr1(uint32_t bit)
{
  uint32_t t;

  for (t = 0; t < I2C_TIMEOUT; t++)
    {
      uint32_t sr1 = getreg32(STM32_I2C1_SR1);

      if ((sr1 & bit) != 0)
        {
          return 0;
        }

      if ((sr1 & I2C_SR1_AF) != 0)
        {
          putreg32(sr1 & ~I2C_SR1_AF, STM32_I2C1_SR1);   /* limpa o NACK */
          return -1;
        }
    }

  return -1;
}

static void set_cr1(uint32_t bits)
{
  putreg32(getreg32(STM32_I2C1_CR1) | bits, STM32_I2C1_CR1);
}

static void clear_cr1(uint32_t bits)
{
  putreg32(getreg32(STM32_I2C1_CR1) & ~bits, STM32_I2C1_CR1);
}

/* START e endereco. rw = 0 escrever, 1 ler */

static int start_and_address(uint8_t addr, int rw)
{
  uint32_t t;

  for (t = 0; (getreg32(STM32_I2C1_SR2) & I2C_SR2_BUSY) != 0; t++)
    {
      if (t >= I2C_TIMEOUT)
        {
          return -1;
        }
    }

  set_cr1(I2C_CR1_START);

  if (wait_sr1(I2C_SR1_SB) < 0)
    {
      return -1;
    }

  putreg32((uint32_t)((addr << 1) | rw), STM32_I2C1_DR);

  if (wait_sr1(I2C_SR1_ADDR) < 0)
    {
      set_cr1(I2C_CR1_STOP);
      return -1;
    }

  return 0;
}

static void clear_addr(void)
{
  (void)getreg32(STM32_I2C1_SR1);       /* ler SR1 e depois SR2 limpa ADDR */
  (void)getreg32(STM32_I2C1_SR2);
}

void stm32_i2c1_init(uint32_t pclk_hz)
{
  uint32_t mhz = pclk_hz / 1000000;
  uint32_t regval;

  /* 1. Liga o clock do I2C1 (barramento APB1) */

  regval  = getreg32(STM32_RCC_APB1ENR);
  regval |= RCC_APB1ENR_I2C1EN;
  putreg32(regval, STM32_RCC_APB1ENR);
  (void)getreg32(STM32_RCC_APB1ENR);

  /* 2. PB6 (SCL) e PB7 (SDA): funcao alternativa AF4, open-drain */

  stm32_gpio_config(GPIO_PORTB | GPIO_PIN6 | GPIO_ALT | GPIO_AF4 |
                    GPIO_OPENDRAIN | GPIO_PULLUP);
  stm32_gpio_config(GPIO_PORTB | GPIO_PIN7 | GPIO_ALT | GPIO_AF4 |
                    GPIO_OPENDRAIN | GPIO_PULLUP);

  /* 3. Reset do periferico, para comecar de um estado conhecido */

  putreg32(I2C_CR1_SWRST, STM32_I2C1_CR1);
  putreg32(0, STM32_I2C1_CR1);

  /* 4. Temporizacao para 100 kHz:
   *    CR2.FREQ = clock do APB1 em MHz
   *    CCR      = clock / (2 x 100 kHz)   -> metade do periodo do SCL
   *    TRISE    = clock em MHz + 1        -> subida maxima de 1000 ns
   */

  putreg32(mhz, STM32_I2C1_CR2);
  putreg32(pclk_hz / (2 * 100000), STM32_I2C1_CCR);
  putreg32(mhz + 1, STM32_I2C1_TRISE);

  /* 5. Liga o I2C1 */

  putreg32(I2C_CR1_PE, STM32_I2C1_CR1);
}

int stm32_i2c1_write(uint8_t addr, const uint8_t *data, int len)
{
  int i;

  if (start_and_address(addr, 0) < 0)
    {
      return -1;
    }

  clear_addr();

  for (i = 0; i < len; i++)
    {
      if (wait_sr1(I2C_SR1_TXE) < 0)
        {
          set_cr1(I2C_CR1_STOP);
          return -1;
        }

      putreg32(data[i], STM32_I2C1_DR);
    }

  if (len > 0 && wait_sr1(I2C_SR1_BTF) < 0)
    {
      set_cr1(I2C_CR1_STOP);
      return -1;
    }

  set_cr1(I2C_CR1_STOP);
  return 0;
}

int stm32_i2c1_read(uint8_t addr, uint8_t *data, int len)
{
  int i;

  if (len <= 0)
    {
      return -1;
    }

  set_cr1(I2C_CR1_ACK);

  if (start_and_address(addr, 1) < 0)
    {
      clear_cr1(I2C_CR1_ACK);
      return -1;
    }

  if (len == 1)
    {
      /* Um byte so: NACK e STOP ja programados antes de ele chegar */

      clear_cr1(I2C_CR1_ACK);
      clear_addr();
      set_cr1(I2C_CR1_STOP);
    }
  else
    {
      clear_addr();
    }

  for (i = 0; i < len; i++)
    {
      if (len > 1 && i == len - 1)
        {
          /* Ultimo byte: responde NACK e encerra com STOP */

          clear_cr1(I2C_CR1_ACK);
          set_cr1(I2C_CR1_STOP);
        }

      if (wait_sr1(I2C_SR1_RXNE) < 0)
        {
          set_cr1(I2C_CR1_STOP);
          return -1;
        }

      data[i] = (uint8_t)getreg32(STM32_I2C1_DR);
    }

  return 0;
}