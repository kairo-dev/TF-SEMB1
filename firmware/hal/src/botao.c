#include "arduino.h"
#include "botao.h"

#define DEBOUNCE_MS  20

void botao_init(botao_t *b, int pino)
{
  b->pino             = pino;
  b->estado           = HIGH;
  b->leitura_anterior = HIGH;
  b->t_mudanca        = millis();

  pinMode(pino, INPUT);
}

bool botao_apertou(botao_t *b)
{
  int leitura = digitalRead(b->pino);

  /* Se a leitura mudou (ou quicou), recomeca o cronometro */

  if (leitura != b->leitura_anterior)
    {
      b->leitura_anterior = leitura;
      b->t_mudanca        = millis();
    }

  /* a leitura esta parada ha pelo menos DEBOUNCE_MS? */
  /* agora - ultima_vez_q_a_leitura_mudou >= 20 mili*/

 if ((millis() - b->t_mudanca) >= DEBOUNCE_MS && leitura != b->estado)
    {
      b->estado = leitura;

      /*  so conta o toque quando o novo estado e "apertado" */

      if ( b->estado == LOW )
        {
          return true;
        }
    }

  return false;
}