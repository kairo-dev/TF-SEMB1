/****************************************************************************
 * hal/src/ssd1306.c
 *
 *   Driver do display OLED SSD1306 (128x64) sobre o driver de I2C1.
 *
 *   Protocolo: cada transacao I2C comeca com um byte de controle:
 *     0x00 = os bytes seguintes sao COMANDOS
 *     0x40 = os bytes seguintes sao DADOS (pixels)
 *   Na memoria do display, a tela e dividida em 8 "paginas" de 8 linhas.
 *   Cada byte de dado e uma coluna de 8 pixels (bit 0 = pixel de cima).
 *
 ****************************************************************************/

#include "fonte5x7.h"
#include "ssd1306.h"
#include "stm32_i2c.h"

/* Copia da tela na RAM: 128 colunas x 8 paginas = 1024 bytes */

static uint8_t g_tela[SSD1306_LARGURA * SSD1306_ALTURA / 8];

static int comandos(const uint8_t *cmds, int n)
{
  uint8_t buf[32];
  int i;

  buf[0] = 0x00;                      /* byte de controle: comandos */

  for (i = 0; i < n; i++)
    {
      buf[i + 1] = cmds[i];
    }

  return stm32_i2c1_write(SSD1306_ENDERECO, buf, n + 1);
}

int ssd1306_init(void)
{
  static const uint8_t init[] =
  {
    0xAE,         /* desliga o display enquanto configura   */
    0xD5, 0x80,   /* frequencia do oscilador interno         */
    0xA8, 0x3F,   /* 64 linhas                               */
    0xD3, 0x00,   /* sem deslocamento vertical               */
    0x40,         /* primeira linha = 0                      */
    0x8D, 0x14,   /* liga a bomba de carga (gera a tensao)   */
    0x20, 0x00,   /* enderecamento horizontal                */
    0xA1,         /* espelha as colunas (tela na posicao certa) */
    0xC8,         /* espelha as linhas                       */
    0xDA, 0x12,   /* configuracao dos pinos de linha (64 px) */
    0x81, 0xCF,   /* contraste                               */
    0xD9, 0xF1,   /* periodo de pre-carga                    */
    0xDB, 0x40,   /* nivel de VCOMH                          */
    0xA4,         /* mostra o conteudo da memoria            */
    0xA6,         /* normal (pixel 1 = aceso)                */
    0xAF          /* liga o display                          */
  };

  ssd1306_limpar();

  if (comandos(init, sizeof(init)) < 0)
    {
      return -1;
    }

  return ssd1306_atualizar();
}

void ssd1306_limpar(void)
{
  int i;

  for (i = 0; i < (int)sizeof(g_tela); i++)
    {
      g_tela[i] = 0;
    }
}

static void pixel(int x, int y)
{
  if (x < 0 || x >= SSD1306_LARGURA || y < 0 || y >= SSD1306_ALTURA)
    {
      return;
    }

  /* Pagina = y / 8; dentro da pagina, o bit (y % 8) */

  g_tela[(y / 8) * SSD1306_LARGURA + x] |= (uint8_t)(1 << (y % 8));
}

/* Escreve um texto com o canto de cima a esquerda em (x, y).
 * escala 1 = letras de 5x7 pixels; escala 2 = letras de 10x14 pixels.
 * Cada letra ocupa (6 x escala) pixels de largura. */

void ssd1306_escrever(int x, int y, const char *texto, int escala)
{
  while (*texto != '\0')
    {
      char c = *texto++;
      int  col;
      int  lin;

      if (c >= 'a' && c <= 'z')
        {
          c = c - 'a' + 'A';          /* a fonte so tem maiusculas */
        }

      if (c < FONTE_PRIMEIRO || c > FONTE_ULTIMO)
        {
          c = ' ';
        }

      for (col = 0; col < 5; col++)
        {
          uint8_t bits = g_fonte5x7[c - FONTE_PRIMEIRO][col];

          for (lin = 0; lin < 7; lin++)
            {
              if ((bits >> lin) & 1)
                {
                  int dx;
                  int dy;

                  for (dx = 0; dx < escala; dx++)
                    {
                      for (dy = 0; dy < escala; dy++)
                        {
                          pixel(x + col * escala + dx, y + lin * escala + dy);
                        }
                    }
                }
            }
        }

      x += 6 * escala;
    }
}

int ssd1306_atualizar_pagina(int pagina)
{
  uint8_t janela[] =
  {
    0x21, 0, SSD1306_LARGURA - 1,     /* colunas 0 a 127      */
    0x22, 0, 0                        /* so a pagina pedida   */
  };
  uint8_t buf[1 + SSD1306_LARGURA];
  int i;

  janela[4] = (uint8_t)pagina;
  janela[5] = (uint8_t)pagina;

  if (comandos(janela, sizeof(janela)) < 0)
    {
      return -1;
    }

  buf[0] = 0x40;                      /* byte de controle: dados */

  for (i = 0; i < SSD1306_LARGURA; i++)
    {
      buf[i + 1] = g_tela[pagina * SSD1306_LARGURA + i];
    }

  return stm32_i2c1_write(SSD1306_ENDERECO, buf, sizeof(buf));
}

int ssd1306_atualizar(void)
{
  int pagina;

  for (pagina = 0; pagina < 8; pagina++)
    {
      if (ssd1306_atualizar_pagina(pagina) < 0)
        {
          return -1;
        }
    }

  return 0;
}