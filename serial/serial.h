#include "../io/io.h"

#define SERIAL_COM1_BASE 0x3F8
#define SERIAL_DATA_PORT(base) (base)
#define SERIAL_FIFO_COMMAND_PORT(base) (base + 2)
#define SERIAL_LINE_COMMAND_PORT(base) (base + 3)
#define SERIAL_MODEM_COMMAND_PORT(base) (base + 4)
#define SERIAL_LINE_STATUS_PORT(base) (base + 5)

#define SERIAL_LINE_ENABLE_DLAB 0x80
#define SERIAL_LINE_DISABLE_DLAB 0x03

int serial_is_transmit_fifo_empty(unsigned int com) {
  /* 0x20 = 0010 0000 */ // its the fifo queue empty bit
  return inb(SERIAL_LINE_STATUS_PORT(com)) & 0x20;
}

void serial_configure_baud_rate(unsigned short com, unsigned short divisor) {
  outb(SERIAL_LINE_COMMAND_PORT(com), SERIAL_LINE_ENABLE_DLAB);
  outb(SERIAL_DATA_PORT(com), (divisor >> 8) & 0x00FF);
  outb(SERIAL_DATA_PORT(com), divisor & 0x00FF);
  outb(SERIAL_LINE_COMMAND_PORT(com), SERIAL_LINE_DISABLE_DLAB);
}

void serial_configure_line(unsigned short com) {
  // refer page 28 for decoding value
  // diabling dlab
  outb(SERIAL_LINE_COMMAND_PORT(com), 0x03);
  //  refer page 29 for  table
  outb(SERIAL_FIFO_COMMAND_PORT(com), 0xC7);
  // refer page 30
  outb(SERIAL_MODEM_COMMAND_PORT(com), 0x03);
}

void serial_write(unsigned short com, char c) {
  while (serial_is_transmit_fifo_empty(com) == 0)
    ;
  outb(SERIAL_DATA_PORT(com), c);
}
void serial_write_string(unsigned short com, char *string) {
  unsigned short i = 0;
  while (*(string + i) != '\0') {
    serial_write(com, *(string + i));
    i += 1;
  }
}
