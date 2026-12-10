/****************************************************************************
 * stm32/inc/stm32_i2c.h
 *
 *   Driver do I2C1 (PB6 = SCL, PB7 = SDA), modo mestre, 100 kHz.
 *   As funcoes devolvem 0 quando deu certo e -1 em caso de erro (sem ACK
 *   ou tempo esgotado).
 *
 ****************************************************************************/

#ifndef __STM32_I2C_H
#define __STM32_I2C_H

#include <stdint.h>

void stm32_i2c1_init(uint32_t pclk_hz);
int  stm32_i2c1_write(uint8_t addr, const uint8_t *data, int len);
int  stm32_i2c1_read(uint8_t addr, uint8_t *data, int len);

#endif /* __STM32_I2C_H */