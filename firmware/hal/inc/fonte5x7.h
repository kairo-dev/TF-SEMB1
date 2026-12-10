/****************************************************************************
 * hal/inc/fonte5x7.h
 *
 *   Fonte de 5x7 pixels para o display, do espaco (0x20) ao 'Z' (0x5A).
 *   Cada caractere tem 5 colunas; em cada coluna, o bit 0 e o pixel de cima.
 *
 ****************************************************************************/

#ifndef __HAL_INC_FONTE5X7_H
#define __HAL_INC_FONTE5X7_H

#include <stdint.h>

#define FONTE_PRIMEIRO  0x20
#define FONTE_ULTIMO    0x5A

extern const uint8_t g_fonte5x7[][5];

#endif /* __HAL_INC_FONTE5X7_H */
