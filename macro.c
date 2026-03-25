#include <stdio.h>

#define ARRAY_LEN(arr) (sizeof(arr) / sizeof(arr[0]))

void imprimir(int *arr, size_t len) {
  for (size_t i = 0; i < len; i++) {
    printf("[%zu] = %d\n", i, arr[i]);
  }
}

int main(void) {
  int arr[] = {10, 20, 30, 40, 50};
  imprimir(arr, ARRAY_LEN(arr));
  return 0;
}
