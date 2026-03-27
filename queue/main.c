#include "queue.h"
#include <stdio.h>

int *m(void) {
  int x = 5;
  return &x;
}

int main(void) {
  // queue_create viene de queue.h y no de queue.c puesto
  // que el compilador no conoce la implementacion.
  Queue *q;
  if (!q) {
    fprintf(stderr, "error: queue_create failed\n");
    return 1;
  }

  queue_push(q, 10);
  queue_push(q, 11);
  queue_push(q, 12);

  int val;
  while (queue_pop(q, &val) == 0) {
    printf("pop: %d\n", val);
  }

  queue_destroy(q);
  return 0;
}
