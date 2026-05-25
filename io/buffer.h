/* 1. Definitions & Macros */
#define QUEUE_MAX_SIZE 50 /* Number of strings the queue can hold */
#define STR_LEN 81        /* 80 characters of text + 1 for '\0' */

/* Manually define NULL since we have zero includes */
#ifndef NULL
#define NULL (0)
#endif

/* 2. Structure definition */
typedef struct {
  char data[QUEUE_MAX_SIZE][STR_LEN];
  int front;
  int rear;
  int size;
} StringQueue;

/* 3. Helper Functions (Defined first so other functions can see them) */

void init_queue(StringQueue *q) {
  q->front = 0;
  q->rear = -1;
  q->size = 0;
}

int is_empty(const StringQueue *q) { return (q->size == 0) ? 1 : 0; }

int is_full(const StringQueue *q) {
  return (q->size == QUEUE_MAX_SIZE) ? 1 : 0;
}

/* 4. Core Queue Operations */

// int enqueue(StringQueue *q, const char *src) {
//   if (is_full(q)) {
//     q->front = (q->front + 1) % QUEUE_MAX_SIZE;
//     q->size--;
//   }
//
//   q->rear = (q->rear + 1) % QUEUE_MAX_SIZE;
//
//   int i = 0;
//   while (i < (STR_LEN - 1) && src[i] != '\0') {
//     q->data[q->rear][i] = src[i];
//     i++;
//   }
//   q->data[q->rear][i] = '\0';
//
//   q->size++;
//   return 0;
// }

char *enqueue(StringQueue *q) {
  if (is_full(q)) {
    q->front = (q->front + 1) % QUEUE_MAX_SIZE;
    q->size--;
  }

  q->rear = (q->rear + 1) % QUEUE_MAX_SIZE;
  q->size++;

  q->data[q->rear][0] = '\0';

  return q->data[q->rear];
}
int dequeue(StringQueue *q, char *out_str) {
  if (is_empty(q)) {
    return -1;
  }

  int i = 0;
  while (i < (STR_LEN - 1) && q->data[q->front][i] != '\0') {
    out_str[i] = q->data[q->front][i];
    i++;
  }
  out_str[i] = '\0';

  q->front = (q->front + 1) % QUEUE_MAX_SIZE;
  q->size--;

  return 0;
}

/* 5. Inspection Operations (Using direct pointers) */

const char *peek(const StringQueue *q) {
  if (is_empty(q)) {
    return NULL;
  }
  return q->data[q->front];
}
char *last(StringQueue *q) {
  if (is_empty(q)) {
    return NULL;
  }
  return q->data[q->rear];
}
const char *get_at(const StringQueue *q, int index) {
  if (is_empty(q) || index < 0 || index >= q->size) {
    return NULL;
  }

  int actual_index = (q->front + index) % QUEUE_MAX_SIZE;
  return q->data[actual_index];
}
int strlen(const char *str) {
  int length = 0;

  while (str[length] != '\0') {
    length++;
  }

  return length;
}
void clear_queue(StringQueue *q) {
  q->front = 0;
  q->rear = -1;
  q->size = 0;
}
