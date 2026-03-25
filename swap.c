#include <stdio.h>

// void swap(int *a, int *b) {
//   int temp = *a;
//   *a = *b;
//   *b = temp;
// }

void print_len(int *arr) {
  printf("%zu\n", sizeof(arr)); // 8 — tamaño del puntero, no del array
}

int main(void) {
  // int a = 10;
  // int b = 20;
  // swap(&a, &b);
  // printf("%d %d\n", a, b);

  // int arr[4] = {1, 2, 3, 4};
  // printf("%d\n", arr[1]);
  // int *p = arr;
  // p[1] = 1;
  // printf("%d\n", arr[1]);
  // return 0;
  int arr[4] = {10, 20, 30, 40};
  printf("%zu\n", sizeof(arr)); // 16 — correcto
  print_len(arr);               // 8  — ya decayó, perdiste la info
}
