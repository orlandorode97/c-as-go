#include <stdio.h>

#define ARRAY_LEN(arr) (sizeof(arr) / sizeof(arr[0]))

size_t count_if(const int *arr, size_t len, int (*predicate)(int));

void print_revers(const int *arr, size_t len) {
  const int *end = arr + len;
  for (const int *p = end; p > arr;) {
    --p;
    printf("%d\n", *p);
  }
}

int main(void) {
  int nums[] = {10, 20, 30, 40, 50};
  print_revers(nums, ARRAY_LEN(nums));
  return 0;
}
