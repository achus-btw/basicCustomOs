#pragma once
char *fb = (char *)0x000B8000;
#include "../helpers/mathUtils.h"
#include "buffer.h"
StringQueue textBuffer;
char textBufferReady = 0;

void kmemset(void *ptr, char val, unsigned int len) {
  char *p = (char *)ptr;
  for (unsigned int i = 0; i < len; i++)
    p[i] = val;
}
/* Basic Colors */
#define COLOR_BLACK 0
#define COLOR_BLUE 1
#define COLOR_GREEN 2
#define COLOR_CYAN 3
#define COLOR_RED 4
#define COLOR_MAGENTA 5
#define COLOR_BROWN 6
#define COLOR_LIGHT_GREY 7

/* Light/Intense Variants */
#define COLOR_DARK_GREY 8
#define COLOR_LIGHT_BLUE 9
#define COLOR_LIGHT_GREEN 10
#define COLOR_LIGHT_CYAN 11
#define COLOR_LIGHT_RED 12
#define COLOR_LIGHT_MAGENTA 13
#define COLOR_LIGHT_BROWN 14
#define COLOR_WHITE 15

#define FB_WIDTH 80
#define FB_HEIGHT 25

// ports for cursor
#define FB_COMMAND_PORT 0x3D4
#define FB_DATA_PORT 0x3D5
#define FB_HIGH_BYTE_COMMAND 14
#define FB_LOW_BYTE_COMMAND 15

unsigned char inb(unsigned short port);
void outb(unsigned short port, unsigned char data);

void fb_move_cursor(unsigned short pos) {
  outb(FB_COMMAND_PORT, FB_HIGH_BYTE_COMMAND);
  outb(FB_DATA_PORT, ((pos >> 8) & 0x00FF));
  outb(FB_COMMAND_PORT, FB_LOW_BYTE_COMMAND);
  outb(FB_DATA_PORT, pos & 0x00FF);
}
unsigned short fb_get_cursor_pos(void) {
  unsigned short pos = 0;

  outb(FB_COMMAND_PORT, FB_HIGH_BYTE_COMMAND);
  pos |= ((unsigned short)inb(FB_DATA_PORT)) << 8;

  outb(FB_COMMAND_PORT, FB_LOW_BYTE_COMMAND);
  pos |= inb(FB_DATA_PORT);

  return pos;
}
void fb_write_cell(unsigned int i, char c, unsigned char fg, unsigned char bg) {
  fb[i * 2] = c;
  fb[i * 2 + 1] = ((bg & 0x0F) << 4) | (fg & 0x0F);
}

// primitive and does not support scrolling
void fb_write_string(const char *string) {
  unsigned short i = 0;
  unsigned short pos = fb_get_cursor_pos();
  while (*(string + i) != '\0' && i < 80) {
    fb_write_cell(pos, *(string + i), COLOR_WHITE, COLOR_BLACK);
    pos += 1;
    i += 1;
    if (pos > FB_WIDTH * FB_HEIGHT) {
      pos = 0;
    }
  }
  fb_move_cursor(pos);
}
void fb_write_line(const char *string, int line) {
  int i = 0;
  unsigned int cursorPos = 0;
  char currentChar;
  char lineEnd = 0; // flag for end of line
  while (i < 80) {

    if (lineEnd == 1) {
      fb_write_cell(line * FB_WIDTH + i, ' ', COLOR_WHITE, COLOR_BLACK);
      i++;
      continue;
    }
    cursorPos = line * FB_WIDTH + i;
    currentChar = *(string + i);
    if (currentChar == '\0') {
      lineEnd = 1;
    }
    fb_write_cell(cursorPos, currentChar, COLOR_WHITE, COLOR_BLACK);
    i++;
  }
  fb_move_cursor(cursorPos);
}

// ############################
// ###safe printing utils######
// ############################

void renderTextBufferOutput(void) {
  int n = 0;
  for (int i = math_max(0, textBuffer.size - FB_HEIGHT); i < textBuffer.size;
       i++) {
    const char *text = get_at(&textBuffer, i);
    fb_write_line(text, n);
    n++;
  }
}

void clearTextBuffer(void) { clear_queue(&textBuffer); }
void write(char *string) {
  //"no null_case" limit to stop infinite loops
  char *currentLineBuffer = last(&textBuffer);
  if (!textBufferReady) {
    init_queue(&textBuffer);
    textBufferReady = 1;
  }

  // finding cursor position in the current line
  int idx = 0;
  while (currentLineBuffer != NULL && currentLineBuffer[idx] != '\0') {
    idx++;
  }
  int stringIdx = 0;
  while (string[stringIdx] != '\0') {
    if (string[stringIdx] == '\n' || idx == 80) {
      currentLineBuffer[idx] = '\0';
      currentLineBuffer = enqueue(&textBuffer);
      idx = 0;
      stringIdx++;
      continue;
    }
    currentLineBuffer[idx] = string[stringIdx];
    idx++;
    stringIdx++;
  }

  // and just to be safe
  if (idx < STR_LEN) {
    currentLineBuffer[idx] = '\0';
  } else {
    currentLineBuffer[STR_LEN - 1] = '\0';
  }
  renderTextBufferOutput();
}
