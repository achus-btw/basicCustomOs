#include "io/ioS.h"

void kmain(void) {
  fb_write_cell(0, 'K', COLOR_RED, COLOR_WHITE);
  fb_write_cell(1, 'y', COLOR_BLACK, COLOR_WHITE);
  fb_write_cell(2, 's', COLOR_BLACK, COLOR_WHITE);
  fb_move_cursor(3);
}
