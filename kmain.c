#include "io/io.h"
#include "serial/serial.h"
void kmain(void) {
  fb_write_cell(0, 'K', COLOR_RED, COLOR_WHITE);
  fb_write_cell(1, 'a', COLOR_BLACK, COLOR_WHITE);
  fb_write_cell(2, '\n', COLOR_BLACK, COLOR_WHITE);
  fb_move_cursor(3);
  char m[80 * 25 + 2];
  m[0] = 'a';
  for (int i = 0; i < 25; i += 1) {
    for (int j = 0; j < 80; j += 1) {
      m[i * 80 + j] = (char)(65 + i);
    }
  }
  m[201] = '\n';
  m[301] = '\n';
  m[501] = '\n';
  m[701] = '\n';
  m[801] = '\n';
  m[25 * 80 - 3] = '!'; // problematic line
  m[25 * 80 - 1] = '\0';
  write(m);
  for (int i = 0; i < 10; i++) {

    write(" testPhrase");
    serial_write_string(SERIAL_COM1_BASE, "hallo everynyan");
  }
}
