#include "stack.h"
#include <stdlib.h>

struct Stack {
  int *items;
  size_t capacity;
  size_t len;
};

static int stack_top(const Stack *s, int *out) {
  if (s->len == 0)
    return -1;
  *out = s->items[s->len - 1];
  return 0;
}

Stack *stack_create(size_t capacity) {
  Stack *s = malloc(sizeof(Stack));
  if (!s)
    return NULL;
  s->items = malloc(sizeof(int) * capacity);
  if (!s->items) {
    free(s);
    return NULL;
  }
  s->capacity = capacity;
  s->len = 0;
  return s;
}

void stack_destroy(Stack *s) {
  if (!s)
    return;
  free(s->items);
  free(s);
}

int stack_push(Stack *s, int value) {
  if (s->len == s->capacity)
    return -1;
  int index = s->len;
  s->items[index] = value;
  s->len++;
  return 0;
}

int stack_pop(Stack *s, int *out) {
  int top = stack_top(s, out);
  if (top == 0)
    s->len--;
  return top;
}

int stack_peek(Stack *s, int *out) { return stack_top(s, out); }

size_t stack_len(const Stack *s) { return s->len; }
