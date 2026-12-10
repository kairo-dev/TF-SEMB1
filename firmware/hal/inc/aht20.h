/****************************************************************************
 * hal/inc/aht20.h
 *
 *   Sensor de temperatura e umidade AHT20, no I2C (endereco 0x38).
 *
 *   Os valores saem em DECIMOS, para nao precisar de ponto flutuante:
 *   253 = 25,3 C e 612 = 61,2 %.
 *
 ****************************************************************************/

#ifndef __HAL_INC_AHT20_H
#define __HAL_INC_AHT20_H

#include <stdint.h>

#define AHT20_ENDERECO  0x38

int aht20_init(void);
int aht20_ler(int32_t *temp_decimos, int32_t *umid_decimos);

/* A mesma leitura em duas partes, para o programa nao ficar parado nos
 * 80 ms da medicao: pede a medida e, 80 ms depois, busca o resultado */

int aht20_iniciar_medida(void);
int aht20_ler_resultado(int32_t *temp_decimos, int32_t *umid_decimos);

#endif /* __HAL_INC_AHT20_H */