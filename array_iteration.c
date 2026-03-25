#include <stdio.h>

int main(void) {
  int nums[] = {10, 20, 30, 40, 50};
  size_t len = sizeof(nums) / sizeof(nums[0]);
  for (size_t i = 0; i < len; i++) {
    printf("%d\n", nums[i]); // *(nums + i)
  }

  for (int *p = nums; p < nums + len; p++) {
    printf("%d\n", *p);
  }

  int *end = nums + len;
  for (int *p = nums; p < end; p++) {
    printf("%d\n", *p);
  }
  return 0;
}
