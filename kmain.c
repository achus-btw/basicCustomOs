#include "io/io.h"
#include "serial/serial.h"
void kmain(void) {
  fb_write_cell(0, 'K', COLOR_RED, COLOR_WHITE);
  fb_write_cell(1, 'y', COLOR_BLACK, COLOR_WHITE);
  fb_write_cell(2, 's', COLOR_BLACK, COLOR_WHITE);
  fb_write(3, "hello world  does it work");

  fb_move_cursor(3);

  serial_write_string(SERIAL_COM1_BASE, "hallo everynyan");
}
