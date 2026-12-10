/****************************************************************************
 * hal/src/aht20.c
 *
 *   Driver do sensor AHT20 sobre o driver de I2C1 (datasheet AHT20, secao 5).
 *
 *   Medicao: envia 0xAC 0x33 0x00, espera 80 ms e le 7 bytes:
 *     byte 0      estado (bit 7 = ocupado, bit 3 = calibrado)
 *     bytes 1 a 3 umidade, 20 bits
 *     bytes 3 a 5 temperatura, 20 bits
 *     byte 6      CRC-8 dos 6 primeiros bytes
 *   Conversao: UR = S / 2^20 x 100 %      T = S / 2^20 x 200 - 50 C
 *
 ****************************************************************************/

#include "aht20.h"
#include "stm32_i2c.h"
#include "time_base.h"

/* CRC-8 do datasheet: polinomio 0x31, valor inicial 0xFF */

static uint8_t crc8(const uint8_t *dados, int n)
{
  uint8_t crc = 0xFF;
  int i;
  int b;

  for (i = 0; i < n; i++)
    {
      crc ^= dados[i];

      for (b = 0; b < 8; b++)
        {
          crc = (crc & 0x80) ? (uint8_t)((crc << 1) ^ 0x31) : (uint8_t)(crc << 1);
        }
    }

  return crc;
}

int aht20_init(void)
{
  uint8_t estado;
  static const uint8_t calibrar[] = { 0xBE, 0x08, 0x00 };

  delay(40);                          /* tempo para o sensor ligar */

  if (stm32_i2c1_read(AHT20_ENDERECO, &estado, 1) < 0)
    {
      return -1;                      /* o sensor nao respondeu */
    }

  /* Se o bit "calibrado" (bit 3) estiver zerado, manda o comando de
   * inicializacao do datasheet */

  if ((estado & 0x08) == 0)
    {
      if (stm32_i2c1_write(AHT20_ENDERECO, calibrar, sizeof(calibrar)) < 0)
        {
          return -1;
        }

      delay(10);
    }

  return 0;
}

int aht20_iniciar_medida(void)
{
  static const uint8_t medir[] = { 0xAC, 0x33, 0x00 };

  return stm32_i2c1_write(AHT20_ENDERECO, medir, sizeof(medir));
}

int aht20_ler_resultado(int32_t *temp_decimos, int32_t *umid_decimos)
{
  uint8_t  d[7];
  uint32_t s_umid;
  uint32_t s_temp;

  if (stm32_i2c1_read(AHT20_ENDERECO, d, sizeof(d)) < 0)
    {
      return -1;
    }

  if ((d[0] & 0x80) != 0)             /* ainda ocupado */
    {
      return -1;
    }

  if (crc8(d, 6) != d[6])             /* dados corrompidos */
    {
      return -1;
    }

  /* Junta os 20 bits de cada medida */

  s_umid = ((uint32_t)d[1] << 12) | ((uint32_t)d[2] << 4) | (d[3] >> 4);
  s_temp = (((uint32_t)d[3] & 0x0F) << 16) | ((uint32_t)d[4] << 8) | d[5];

  /* Mesma conversao do datasheet, em decimos: x10 */

  *umid_decimos = (int32_t)((s_umid * 1000U) >> 20);
  *temp_decimos = (int32_t)((s_temp * 2000U) >> 20) - 500;

  return 0;
}

int aht20_ler(int32_t *temp_decimos, int32_t *umid_decimos)
{
  if (aht20_iniciar_medida() < 0)
    {
      return -1;
    }

  delay(80);                          /* tempo de medicao do datasheet */

  return aht20_ler_resultado(temp_decimos, umid_decimos);
}