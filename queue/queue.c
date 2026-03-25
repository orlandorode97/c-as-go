#include "queue.h"
#include <stdlib.h>

struct Queue {
  int *items;
  size_t len;
  size_t capacity;
};

Queue *queue_create(size_t capacity) {
  // sizeof int retorna 4 bytes * la capacidad del queue
  Queue *q = malloc(sizeof(Queue));
  if (!q)
    return NULL;
  q->items = malloc(sizeof(int) * capacity);
  if (!q->items) {
    free(q);
    return NULL;
  }

  q->len = 0;
  q->capacity = capacity;
  return q;
}

void queue_destroy(Queue *q) {
  if (!q)
    return;
  free(q->items);
  free(q);
}

int queue_push(Queue *q, int value) {
  // cuando la queue està lleno
  if (q->len == q->capacity)
    return -1;
  int index = q->len;
  q->items[index] = value;
  q->len++;
  return 0;
}

int queue_pop(Queue *q, int *out) {
  if (q->len == 0)
    return -1;
  *out = q->items[0];
  for (size_t i = 1; i < q->len; i++) {
    q->items[i - 1] = q->items[i];
  }
  q->len--;
  return 0;
}

size_t queue_len(const Queue *q) { return q->len; }
