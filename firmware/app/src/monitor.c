/****************************************************************************
 * app/src/monitor.c
 *
 *   Monitor Ambiental de Temperatura e Umidade com Alarme.
 *
 *   - le o AHT20 a cada 1 s (sem o sensor, usa uma temperatura simulada);
 *   - mostra temperatura, umidade, limite e estado no display;
 *   - botao 1 aumenta o limite em 1 C, botao 2 diminui;
 *   - alarme (LED vermelho + buzzer) acima do limite, com histerese de
 *     0,5 C: so volta ao normal (LED verde) abaixo do limite menos 0,5 C;
 *   - manda uma linha por segundo pela UART.
 *
 *   Temperaturas e umidades em DECIMOS: 253 = 25,3.
 *
 ****************************************************************************/

#include <stdbool.h>
#include <stdint.h>

#include "aht20.h"
#include "arduino.h"
#include "board.h"
#include "botao.h"
#include "serial.h"
#include "ssd1306.h"
#include "stm32_i2c.h"

#define PERIODO_LEITURA_MS  1000
#define HISTERESE_DECIMOS   5          /* 0,5 C */
#define LIMITE_INICIAL_C    30
#define LIMITE_MIN_C        0
#define LIMITE_MAX_C        60

/****************************************************************************
 * Estado do sistema
 ****************************************************************************/

static botao_t  g_botao_mais;
static botao_t  g_botao_menos;

static int32_t  g_temp = 0;            /* decimos de C */
static int32_t  g_umid = 0;            /* decimos de % */
static int32_t  g_limite_c = LIMITE_INICIAL_C;
static bool     g_alarme = false;
static bool     g_sensor_ok = false;
static bool     g_display_ok = false;

static uint32_t g_t_leitura = 0;
static bool     g_medindo = false;     /* pediu a medida e espera 80 ms */
static int      g_pagina = 8;          /* proxima pagina do display a enviar (8 = nada) */

/* Temperatura simulada, enquanto o sensor nao esta ligado: sobe e desce
 * entre 24,0 e 34,0 C, meio grau por segundo */

static int32_t  g_sim_temp = 240;
static int32_t  g_sim_passo = 5;

/****************************************************************************
 * Texto: numeros para string (sem printf)
 ****************************************************************************/

/* Escreve um inteiro em 'dst' e devolve quantos caracteres escreveu */

static int int_para_texto(int32_t v, char *dst)
{
  char tmp[11];
  int n = 0;
  int k = 0;

  if (v < 0)
    {
      dst[k++] = '-';
      v = -v;
    }

  do
    {
      tmp[n++] = (char)('0' + (v % 10));
      v /= 10;
    }
  while (v != 0);

  while (n > 0)
    {
      dst[k++] = tmp[--n];
    }

  dst[k] = '\0';
  return k;
}

/* Decimos para texto com uma casa: 253 -> "25.3" */

static void decimos_para_texto(int32_t d, char *dst)
{
  int k = 0;

  if (d < 0)
    {
      dst[k++] = '-';
      d = -d;
    }

  k += int_para_texto(d / 10, &dst[k]);
  dst[k++] = '.';
  dst[k++] = (char)('0' + (d % 10));
  dst[k] = '\0';
}

/* Junta duas strings: dst = a + b */

static void juntar(char *dst, const char *a, const char *b)
{
  while (*a != '\0')
    {
      *dst++ = *a++;
    }

  while (*b != '\0')
    {
      *dst++ = *b++;
    }

  *dst = '\0';
}

/****************************************************************************
 * Partes da aplicacao
 ****************************************************************************/

/* Sem sensor: temperatura simulada e umidade fixa */

static void simular_temperatura(void)
{
  g_sim_temp += g_sim_passo;

  if (g_sim_temp >= 340 || g_sim_temp <= 240)
    {
      g_sim_passo = -g_sim_passo;
    }

  g_temp = g_sim_temp;
  g_umid = 500;
}

static void atualizar_alarme(void)
{
  int32_t limite = g_limite_c * 10;

  if (!g_alarme && g_temp > limite)
    {
      g_alarme = true;
    }
  else if (g_alarme && g_temp < limite - HISTERESE_DECIMOS)
    {
      g_alarme = false;
    }

  digitalWrite(PIN_LED_VERMELHO, g_alarme ? HIGH : LOW);
  digitalWrite(PIN_LED_VERDE,    g_alarme ? LOW  : HIGH);
}

static void atualizar_buzzer(void)
{
  /* Com alarme, o buzzer apita 200 ms a cada 1 s */

  bool ligado = g_alarme && ((millis() % 1000) < 200);

  digitalWrite(PIN_BUZZER, ligado ? HIGH : LOW);
}

static void mostrar_display(void)
{
  char num[12];
  char linha[24];

  if (!g_display_ok)
    {
      return;
    }

  ssd1306_limpar();

  ssd1306_escrever(0, 0, "MONITOR AMBIENTAL", 1);

  decimos_para_texto(g_temp, num);
  juntar(linha, num, " C");
  ssd1306_escrever(0, 18, linha, 2);

  decimos_para_texto(g_umid, num);
  juntar(linha, "UMIDADE: ", num);
  juntar(linha, linha, " %");
  ssd1306_escrever(0, 34, linha, 1);

  int_para_texto(g_limite_c, num);
  juntar(linha, "LIMITE: ", num);
  juntar(linha, linha, " C");
  ssd1306_escrever(0, 44, linha, 1);

  ssd1306_escrever(0, 56, g_alarme ? "ALARME!" : "OK", 1);

  if (!g_sensor_ok)
    {
      ssd1306_escrever(80, 56, "SIMUL.", 1);
    }

  g_pagina = 0;      /* manda a tela nova aos poucos, uma pagina por volta */
}

static void enviar_serial(void)
{
  char num[12];

  serial_print("T=");
  decimos_para_texto(g_temp, num);
  serial_print(num);
  serial_print("C UR=");
  decimos_para_texto(g_umid, num);
  serial_print(num);
  serial_print("% LIMITE=");
  serial_print_int(g_limite_c);
  serial_print("C ESTADO=");
  serial_print(g_alarme ? "ALARME" : "OK");
  serial_print(g_sensor_ok ? "\n" : " (simulado)\n");
}

/****************************************************************************
 * setup() e loop()
 ****************************************************************************/

void setup(void)
{
  pinMode(PIN_LED_VERDE, OUTPUT);
  pinMode(PIN_LED_VERMELHO, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);

  botao_init(&g_botao_mais, PIN_BOTAO_1);
  botao_init(&g_botao_menos, PIN_BOTAO_2);

  serial_begin(115200);
  serial_print("Monitor Ambiental iniciado\n");

  stm32_i2c1_init(BOARD_SYSCLK_FREQUENCY);

  g_display_ok = (ssd1306_init() == 0);
  serial_print(g_display_ok ? "display: ok\n" : "display: nao respondeu\n");

  g_sensor_ok = (aht20_init() == 0);
  serial_print(g_sensor_ok ? "sensor: ok\n" : "sensor: nao respondeu, usando simulacao\n");
}

void loop(void)
{
  /* Botoes: o tempo todo, sem esperar */

  if (botao_apertou(&g_botao_mais) && g_limite_c < LIMITE_MAX_C)
    {
      g_limite_c++;
      atualizar_alarme();
      mostrar_display();
    }

  if (botao_apertou(&g_botao_menos) && g_limite_c > LIMITE_MIN_C)
    {
      g_limite_c--;
      atualizar_alarme();
      mostrar_display();
    }

  /* Leitura periodica: uma vez por segundo (timer = SysTick + millis) */

  if (!g_medindo && millis() - g_t_leitura >= PERIODO_LEITURA_MS)
    {
      g_t_leitura = millis();

      if (!g_sensor_ok)
        {
          g_sensor_ok = (aht20_init() == 0);   /* o sensor foi ligado agora? */
        }

      if (g_sensor_ok && aht20_iniciar_medida() == 0)
        {
          g_medindo = true;                    /* resultado daqui a 80 ms */
        }
      else
        {
          g_sensor_ok = false;
          simular_temperatura();
          atualizar_alarme();
          mostrar_display();
          enviar_serial();
        }
    }

  /* 80 ms depois de pedir a medida, busca o resultado */

  if (g_medindo && millis() - g_t_leitura >= 80)
    {
      g_medindo = false;

      if (aht20_ler_resultado(&g_temp, &g_umid) < 0)
        {
          g_sensor_ok = false;
          simular_temperatura();
        }

      atualizar_alarme();
      mostrar_display();
      enviar_serial();
    }

  /* Display: uma pagina (1/8 da tela) por volta, para nao travar os botoes */

  if (g_display_ok && g_pagina < 8)
    {
      ssd1306_atualizar_pagina(g_pagina);
      g_pagina++;
    }

  atualizar_buzzer();
}