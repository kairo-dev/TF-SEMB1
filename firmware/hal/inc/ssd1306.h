/****************************************************************************
 * hal/inc/ssd1306.h
 *
 *   Display OLED 128x64 com controlador SSD1306, no I2C (endereco 0x3C).
 *
 *   O desenho e feito numa copia da tela na RAM (framebuffer de 1 KB) e so
 *   vai para o display quando ssd1306_atualizar() e chamada (a tela toda)
 *   ou ssd1306_atualizar_pagina() (1/8 da tela, para nao travar o programa).
 *
 ****************************************************************************/

#ifndef __HAL_INC_SSD1306_H
#define __HAL_INC_SSD1306_H

#include <stdint.h>

#define SSD1306_ENDERECO  0x3C
#define SSD1306_LARGURA   128
#define SSD1306_ALTURA    64

int  ssd1306_init(void);
void ssd1306_limpar(void);
void ssd1306_escrever(int x, int y, const char *texto, int escala);
int  ssd1306_atualizar(void);
int  ssd1306_atualizar_pagina(int pagina);

#endif /* __HAL_INC_SSD1306_H */
