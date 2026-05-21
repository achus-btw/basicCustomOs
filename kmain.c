#include "io/io.h"
#include "serial/serial.h"
void kmain(void) {
  fb_write_cell(0, 'K', COLOR_RED, COLOR_WHITE);
  fb_write_cell(1, 'y', COLOR_BLACK, COLOR_WHITE);
  fb_write_cell(2, '\n', COLOR_BLACK, COLOR_WHITE);
  fb_move_cursor(3);
  char m[80 * 25 + 1];
  m[0] = 'a';
  for (int i = 1; i <= 80 * 25; i += 1) {
    m[i] = 'b';
  }
  m[25 * 8] = 'c';
  fb_write_string(m);

  serial_write_string(SERIAL_COM1_BASE, "hallo everynyan");
}
