#include <stdio.h>

int buscar(int *arr, size_t len, int objectivo) {
  for (size_t i = 0; i < len; i++) {
    if (objectivo == arr[i]) {
      return (int)i;
    }
  }
  return -1;
}

int main(void) {
  int arr[] = {1, 2, 3, 4, 5, 6, 7, 9, 10};
  size_t len = sizeof(arr) / sizeof(arr[0]);
  int index = buscar(arr, len, 7);
  printf("Indice: %d\n", index);
}
