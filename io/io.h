#pragma once
char *fb = (char *)0x000B8000;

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

typedef struct Node {
  char *data;
  struct Node *next;
} Node;

Node *create(int val) {
  Node *n = malloc(sizeof(Node));
  n->data = val;
  n->next = NULL;
  return n;
}

// add to front
void push(Node **head, int val) {
  Node *n = create(val);
  n->next = *head;
  *head = n;
}

// add to back
void append(Node **head, char *val) {
  Node *n = create(val);
  if (!*head) {
    *head = n;
    return;
  }
  Node *cur = *head;
  while (cur->next)
    cur = cur->next;
  cur->next = n;
}

void delete (Node **head, char *val) {
  Node *cur = *head, *prev = NULL;
  while (cur && cur->data != val) {
    prev = cur;
    cur = cur->next;
  }
  if (!cur)
    return; // not found
  if (prev)
    prev->next = cur->next;
  else
    *head = cur->next;
  free(cur);
}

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

void fb_write_string(char *string) {
  unsigned short i = 0;
  unsigned short pos = fb_get_cursor_pos();
  while (*(string + i) != '\0') {
    if (*(string + i) == '\n') {
      pos += FB_WIDTH - (pos % FB_WIDTH);
      i += 1;
      continue;
    }
    fb_write_cell(pos, *(string + i), COLOR_WHITE, COLOR_BLACK);
    pos += 1;
    i += 1;
  }
  fb_move_cursor(pos);
}
