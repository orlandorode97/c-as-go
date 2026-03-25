#include <stdio.h>

int main(void) {
  int x = 42;
  int *p = &x;
  int **pp = &p;

  printf("p   = %p\n", (void *)p);
  printf("*pp = %p\n", (void *)*pp); // misma dirección
  printf("**pp = %d\n", **pp);       // 42
}
