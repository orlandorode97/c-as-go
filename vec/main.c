#include "vec.h"
#include <stdio.h>

int main(void) {
  Vec v = vec_create();
  vec_push(&v, 1);
  vec_push(&v, 2);
  vec_push(&v, 3);
  vec_push(&v, 4);
  vec_push(&v, 5);
  int cap = vec_cap(&v);
  printf("current cap: %d\n", cap);
  vec_shrink_to_fit(&v);
  cap = vec_cap(&v);
  printf("current cap: %d\n", cap);
  return 0;
}
