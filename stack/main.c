#include "stack.h"
#include <stdio.h>

int main(void) {
  Stack *s = stack_create(3);
  if (!s) {
    fprintf(stderr, "error: stack_create failed\n");
    return 1;
  }
  stack_push(s, 1);
  stack_push(s, 2);
  stack_push(s, 3);
  int out;
  if (stack_peek(s, &out) == -1) {
    fprintf(stderr, "error on peek: stack is empty \n");
  }

  printf("peek stack element: %d\n", out);
  while (stack_pop(s, &out) == 0) {
    printf("pop %d\n", out);
  }

  if (stack_pop(s, &out) == -1) {
    fprintf(stderr, "error on pop: stack is empty \n");
  }

  stack_destroy(s);

  return 0;
}
