#include <stdio.h>

int main(void) {
  fprintf(stdout, "A");
  fprintf(stderr, "B");
  fprintf(stdout, "C");
  return 0;
}
