/****************************************************************************
 * hal/src/serial.c
 *
 *   Serial no estilo do Arduino, sobre a USART2.
 *
 ****************************************************************************/

#include "board.h"
#include "serial.h"
#include "stm32_usart.h"

void serial_begin(uint32_t baud)
{
  /* BRR = clock / baud, arredondado */

  stm32_usart2_init((BOARD_SYSCLK_FREQUENCY + baud / 2) / baud);
}

void serial_print(const char *texto)
{
  while (*texto != '\0')
    {
      if (*texto == '\n')
        {
          stm32_usart2_putc('\r');    /* o terminal do PC quer \r\n */
        }

      stm32_usart2_putc(*texto);
      texto++;
    }
}

void serial_print_int(int32_t valor)
{
  char     digitos[11];
  int      n = 0;
  uint32_t v;

  if (valor < 0)
    {
      stm32_usart2_putc('-');
      v = (uint32_t)(-valor);
    }
  else
    {
      v = (uint32_t)valor;
    }

  /* Separa os digitos do fim para o comeco, e depois envia na ordem */

  do
    {
      digitos[n++] = '0' + (v % 10);
      v /= 10;
    }
  while (v != 0);

  while (n > 0)
    {
      stm32_usart2_putc(digitos[--n]);
    }
}


void serial_print_hex8(uint8_t valor)
{
  const char *hex = "0123456789ABCDEF";

  stm32_usart2_putc('0');
  stm32_usart2_putc('x');
  stm32_usart2_putc(hex[(valor >> 4) & 0x0f]);
  stm32_usart2_putc(hex[valor & 0x0f]);
}