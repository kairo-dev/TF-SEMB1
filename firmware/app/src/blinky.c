/****************************************************************************
 * app/src/blinky.c
 *
 *   Teste do I2C: procura todos os enderecos e mostra quem respondeu (ACK).
 *
 ****************************************************************************/

#include "arduino.h"
#include "board.h"
#include "serial.h"
#include "stm32_i2c.h"

void setup(void)
{
  uint8_t addr;

  pinMode(PIN_LED_VERDE, OUTPUT);
  digitalWrite(PIN_LED_VERDE, HIGH);        /* marco 0: o programa comecou */

  serial_begin(115200);
  serial_print("1. serial ok\n");           /* marco 1 */

  stm32_i2c1_init(BOARD_SYSCLK_FREQUENCY);
  serial_print("2. i2c iniciado\n");        /* marco 2 */

  serial_print("Procurando dispositivos I2C...\n");

  for (addr = 0x08; addr <= 0x77; addr++)
    {
      if (stm32_i2c1_write(addr, 0, 0) == 0)
        {
          serial_print("  respondeu (ACK): ");
          serial_print_hex8(addr);
          serial_print("\n");
        }
    }

  serial_print("Fim da busca\n");
}

void loop(void)
{
}