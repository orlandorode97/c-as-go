# Compilar cada unidad por separado
clang -Wall -Wextra -Werror -g -fsanitize=address,undefined -c queue.c -o queue.o
clang -Wall -Wextra -Werror -g -fsanitize=address,undefined -c main.c  -o main.o

# Linkear
clang -fsanitize=address,undefined queue.o main.o -o queue_demo

# O en un solo paso mientras desarrollas
clang -Wall -Wextra -Werror -g -fsanitize=address,undefined queue.c main.c -o queue_demo
```

---

## El mapa mental completo
```
queue.h ──────────────────────────────────────────────────
  struct Queue;        ← tipo incompleto, solo existe
  Queue *queue_create(...)  ← firmas publicas

       ↓ incluye              ↓ incluye
  queue.c                  main.c
  struct Queue {           Queue *q = queue_create(8);
      int *items;          queue_push(q, 10);
      size_t len;          // q->len = 999 ← NO COMPILA
      size_t capacity;
  };
  // implementacion real
