#include <stdio.h>

typedef int (*predicate_func)(int);

int is_even(int n) { return n % 2 == 0; }

int is_positive(int n) { return n > 0; }

size_t count_if(const int *arr, size_t len, predicate_func predicate) {
  size_t counter = 0;
  const int *end = arr + len;

  for (const int *p = arr; p < end; p++) {
    if (predicate(*p)) {
      counter++;
    }
  }

  printf("%zu\n", counter);
  return counter;
}

int main(void) {
  int nums[] = {10, 20, 30, 40, 55, -1, -2};
  size_t len = sizeof(nums) / sizeof(nums[0]);
  size_t even_numbers = count_if(nums, len, is_even);
  size_t positive_numbers = count_if(nums, len, is_positive);
  printf("Even numbers: %zu\n", even_numbers);
  printf("Positive numbers: %zu\n", positive_numbers);

  return 0;
}
