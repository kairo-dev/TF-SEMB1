/****************************************************************************
 * hal/inc/serial.h
 *
 *   Serial no estilo do Arduino, sobre a USART2.
 *
 ****************************************************************************/

#ifndef __HAL_INC_SERIAL_H
#define __HAL_INC_SERIAL_H

#include <stdint.h>

void serial_begin(uint32_t baud);
void serial_print(const char *texto);
void serial_print_int(int32_t valor);

void serial_print_hex8(uint8_t valor);

#endif /* __HAL_INC_SERIAL_H */