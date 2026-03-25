#include <stdio.h>

// Convención: primero el puntero, luego el tamaño
void imprimir(int *arr, size_t len) {
  for (size_t i = 0; i < len; i++) {
    printf("%d\n", arr[i]);
  }
}

void duplicar(int *arr, size_t len) {
  for (size_t i = 0; i < len; i++) {
    arr[i] *= 2; // modifica el array original directamente
  }
}

int main(void) {
  int arr[4] = {10, 20, 30, 40};
  size_t len = sizeof(arr) / sizeof(arr[0]); // 16 / 4 = 4

  imprimir(arr, len); // 10 20 30 40

  duplicar(arr, len);

  imprimir(arr, len); // 20 40 60 80 — arr original modificado
}
