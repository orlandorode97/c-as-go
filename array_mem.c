#include <stdio.h>

int main(void) {
  int nums[] = {10, 20, 30, 40, 50};
  // printf("%d\n", nums[3]);
  // printf("%d\n", *(nums + 3));

  // printf("%d\n", 3 [nums]);
  int a = nums[3];
  int b = *(nums + 3);
  printf("%d\n", a);
  printf("%d\n", b);
  return 0;
}
