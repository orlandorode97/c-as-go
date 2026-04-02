#include <stddef.h> // offsetof
#include <stdio.h>

struct Foo {
  char a;
  int b;
  char c;
};

struct FooPacked {
  int b; // campo más grande primero
  char a;
  char c;
};

struct Bar {
  double x; // 8 bytes
  char y;   // 1 byte
  int z;    // 4 bytes
  char w;   // 1 byte
};

struct BarPacked {
  double x; // 8 bytes
  int z;    // 4 bytes
  char y;   // 1 byte
  char w;   // 1 byte
};

struct __attribute__((packed)) FooPackedForce {
  char a;
  int b;
  char c;
};

int main(void) {
  printf("=== struct Foo (original) ===\n");
  printf("sizeof : %zu\n", sizeof(struct Foo));
  printf("offsetof a: %zu\n", offsetof(struct Foo, a));
  printf("offsetof b: %zu\n", offsetof(struct Foo, b));
  printf("offsetof c: %zu\n", offsetof(struct Foo, c));

  printf("\n=== struct FooPacked (reordenado) ===\n");
  printf("sizeof : %zu\n", sizeof(struct FooPacked));
  printf("offsetof b: %zu\n", offsetof(struct FooPacked, b));
  printf("offsetof a: %zu\n", offsetof(struct FooPacked, a));
  printf("offsetof c: %zu\n", offsetof(struct FooPacked, c));

  printf("=== struct Bar (original) ===\n");
  printf("sizeof : %zu\n", sizeof(struct Bar));
  printf("offsetof a: %zu\n", offsetof(struct Bar, x));
  printf("offsetof b: %zu\n", offsetof(struct Bar, y));
  printf("offsetof c: %zu\n", offsetof(struct Bar, z));
  printf("offsetof c: %zu\n", offsetof(struct Bar, w));

  printf("=== struct BarPacked (original) ===\n");
  printf("sizeof : %zu\n", sizeof(struct BarPacked));
  printf("offsetof a: %zu\n", offsetof(struct BarPacked, x));
  printf("offsetof c: %zu\n", offsetof(struct BarPacked, z));
  printf("offsetof b: %zu\n", offsetof(struct BarPacked, y));
  printf("offsetof c: %zu\n", offsetof(struct BarPacked, w));

  printf("\n=== FooPackedForce (packed) ===\n");
  printf("sizeof : %zu\n", sizeof(struct FooPackedForce));
  printf("offsetof a: %zu\n", offsetof(struct FooPackedForce, a));
  printf("offsetof b: %zu\n", offsetof(struct FooPackedForce, b));
  printf("offsetof c: %zu\n", offsetof(struct FooPackedForce, c));

  struct FooPackedForce foo = {.a = 'X', .b = 42, .c = 'Z'};
  int *ptr = &foo.b;
  printf("valor via ptr: %d\n", *ptr);

  return 0;
}
