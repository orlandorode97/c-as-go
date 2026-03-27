#include <stdio.h>
#include <stdlib.h>

typedef struct {
  int *caracoles;
} Cara;

int main(void) {
  Cara c;
  int *t = malloc(sizeof(int) * 3);
  if (t == NULL) {
    return -1;
  }
  c.caracoles = t;
  c.caracoles[0] = 1;
  c.caracoles[1] = 2;
  c.caracoles[2] = 3;
  int *s = realloc(&c.caracoles, 0);
  c.caracoles = s;
  printf("%d\n", c.caracoles[0]);
}
