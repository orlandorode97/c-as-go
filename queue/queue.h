#ifndef QUEUE_H
#define QUEUE_H

#include <stddef.h> // size_t type

// Forward declaration
// Queue existe como tipo y nada más
// Sin campos. Sin Tamaño
struct Queue;

typedef struct Queue Queue;

// El handle — siempre puntero, porque el compilador no sabe el tamaño
// de Queue, pero sí sabe que un puntero son 8 bytes
Queue *queue_create(size_t capacity);
void queue_destroy(Queue *q);

int queue_push(Queue *q, int value);
int queue_pop(Queue *q, int *out);
size_t queue_len(const Queue *q);

#endif
