#ifndef __HAL_INC_BOTAO_H
#define __HAL_INC_BOTAO_H

#include <stdbool.h>
#include <stdint.h>

typedef struct
{
  int      pino;              /* numero do pino (PIN_BOTAO_1, ...)               */
  int      estado;            /* ultimo estado ESTAVEL: HIGH solto, LOW apertado */
  int      leitura_anterior;  /* ultima leitura, mesmo que ainda esteja quicando */
  uint32_t t_mudanca;         /* millis() da ultima vez que a leitura mudou      */
} botao_t;

void botao_init(botao_t *b, int pino);
bool botao_apertou(botao_t *b);   /* true UMA vez a cada toque */

#endif