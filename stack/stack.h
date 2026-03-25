#ifndef STACK_H
#define STACK_H

#include <stddef.h>
struct Stack;

typedef struct Stack Stack;

Stack *stack_create(size_t capacity);
void stack_destroy(Stack *s);
int stack_push(Stack *s, int value);
int stack_pop(Stack *s, int *out);
int stack_peek(Stack *s, int *out);

size_t stack_len(const Stack *s);
#endif
