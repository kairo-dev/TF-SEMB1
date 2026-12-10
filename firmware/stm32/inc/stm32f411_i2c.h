/****************************************************************************
 * stm32/inc/stm32f411_i2c.h
 *
 *   Registradores do I2C1 do STM32F411 (RM0383, secao 18).
 *
 ****************************************************************************/

#ifndef __STM32F411_I2C_H
#define __STM32F411_I2C_H

#define STM32_I2C1_BASE        0x40005400

/* Register Offsets *********************************************************/

#define STM32_I2C_CR1_OFFSET   0x0000  /* Control register 1        */
#define STM32_I2C_CR2_OFFSET   0x0004  /* Control register 2        */
#define STM32_I2C_DR_OFFSET    0x0010  /* Data register             */
#define STM32_I2C_SR1_OFFSET   0x0014  /* Status register 1         */
#define STM32_I2C_SR2_OFFSET   0x0018  /* Status register 2         */
#define STM32_I2C_CCR_OFFSET   0x001c  /* Clock control register    */
#define STM32_I2C_TRISE_OFFSET 0x0020  /* Tempo maximo de subida    */

/* Register Addresses *******************************************************/

#define STM32_I2C1_CR1         (STM32_I2C1_BASE + STM32_I2C_CR1_OFFSET)
#define STM32_I2C1_CR2         (STM32_I2C1_BASE + STM32_I2C_CR2_OFFSET)
#define STM32_I2C1_DR          (STM32_I2C1_BASE + STM32_I2C_DR_OFFSET)
#define STM32_I2C1_SR1         (STM32_I2C1_BASE + STM32_I2C_SR1_OFFSET)
#define STM32_I2C1_SR2         (STM32_I2C1_BASE + STM32_I2C_SR2_OFFSET)
#define STM32_I2C1_CCR         (STM32_I2C1_BASE + STM32_I2C_CCR_OFFSET)
#define STM32_I2C1_TRISE       (STM32_I2C1_BASE + STM32_I2C_TRISE_OFFSET)

/* Bits *********************************************************************/

#define I2C_CR1_PE             (1 << 0)   /* Liga o periferico            */
#define I2C_CR1_START          (1 << 8)   /* Gera a condicao de START     */
#define I2C_CR1_STOP           (1 << 9)   /* Gera a condicao de STOP      */
#define I2C_CR1_ACK            (1 << 10)  /* Responde ACK ao receber      */
#define I2C_CR1_SWRST          (1 << 15)  /* Reset por software           */

#define I2C_SR1_SB             (1 << 0)   /* START enviado                */
#define I2C_SR1_ADDR           (1 << 1)   /* Endereco enviado e com ACK   */
#define I2C_SR1_BTF            (1 << 2)   /* Byte terminou de ser enviado */
#define I2C_SR1_RXNE           (1 << 6)   /* Chegou um byte               */
#define I2C_SR1_TXE            (1 << 7)   /* Pode mandar o proximo byte   */
#define I2C_SR1_AF             (1 << 10)  /* Sem ACK (NACK)               */

#define I2C_SR2_BUSY           (1 << 1)   /* Barramento ocupado           */

#endif /* __STM32F411_I2C_H */