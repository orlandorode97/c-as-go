#include <stdio.h>

// variable global - vive en el segmento de datos
int global_var = 100;

void inner_function(void) {
  int inner_local = 300;
  printf(" inner_local   @%p\n", (void *)&inner_local);
}

void outer_function(void) {
  int outer_local = 200;
  printf(" outer_local   @%p\n", (void *)&outer_local);
  inner_function();
}

int main(void) {
  int main_local = 42;
  printf("=== Layout de memoria del proceso ===\n\n");

  printf("[STACK]\n");
  printf("  main local   @%p\n", (void *)&main_local);
  outer_function();

  printf("\n[DATA SEGMENT]\n");
  printf("  global_var   @%p\n", (void *)&global_var);

  printf("\n[TEXT SEGMENT]\n");
  printf("  main()    @%p\n", (void *)main);
  printf("  printf()  @%p\n", (void *)printf);

  // Las variables del stack (main_local, outer_local, inner_local) tienen
  // direcciones altas y cercanas entre sí. Nota que inner_local tiene una
  // dirección más baja que outer_local — el stack crece hacia abajo. La
  // variable global está en una región de memoria completamente diferente —
  // mucho más baja. Las funciones (main, printf) están en otra región distinta
  // — el segmento de texto, donde vive el código ejecutable. Cuando
  // inner_function termina, su variable desapareció del stack. Eso es lifetime
  // automático.

  // int a =1;
  // int b =1;
  // int c =1;

  // printf("a @ %p\n", (void*)&a);
  // printf("b @ %p\n", (void*)&b);
  // printf("c @ %p\n", (void*)&c);

  // printf("sizeof(char)  = %zu\n", sizeof(char));
  // printf("sizeof(int)   = %zu\n", sizeof(int));
  // printf("sizeof(long)  = %zu\n", sizeof(long));
  // printf("sizeof(void*) = %zu\n", sizeof(void*));

  // a @ 0x16f8e67c8
  // b @ 0x16f8e67c4
  // c @ 0x16f8e67c0
  // sizeof(char)  = 1
  // sizeof(int)   = 4
  // sizeof(long)  = 8
  // sizeof(void*) = 8

  // char x = 'A';
  // int y = 10;
  // char z = 'B';

  // printf("x (char) @ %p\n", (void*)&x);
  // printf("y (int)  @ %p\n", (void*)&y);
  // printf("z (char) @ %p\n", (void*)&z);

  // printf("diferencia x→y: %ld bytes\n", (char*)&x - (char*)&y);
  // printf("diferencia y→z: %ld bytes\n", (char*)&y - (char*)&z);
  // char   x = 'A';
  //     int    y = 10;
  //     char   z = 'B';
  //     double w = 3.14;

  //     printf("x @ %p\n", (void*)&x);
  //     printf("y @ %p\n", (void*)&y);
  //     printf("z @ %p\n", (void*)&z);
  //     printf("w @ %p\n", (void*)&w);

  //     printf("\ndiferencia z→w: %ld bytes\n", (char*)&z - (char*)&w);

  return 0;
}
