#include "vec.h"
#include <stdlib.h>

#define VEC_INITIAL_CAP 4

Vec vec_create(void) { return (Vec){.data = NULL, .len = 0, .cap = 0}; }

void vec_destroy(Vec *v) {
  free(v->data);  // free(NULL) es válido — si nunca se pusheó nada
  v->data = NULL; // previene use-after-free
  v->len = 0;
  v->cap = 0;
}

int vec_push(Vec *v, int value) {
  if (v->len == v->cap) {
    size_t new_cap = v->cap == 0 ? VEC_INITIAL_CAP : v->cap * 2;
    int *tmp = realloc(v->data, new_cap * sizeof(int));
    if (tmp == NULL) {
      return -1; // v->data sigue válido
    }
    v->data = tmp;
    v->cap = new_cap;
  }
  v->data[v->len++] = value;
  return 0;
}

int vec_get(const Vec *v, size_t i, int *out) {
  if (i >= v->len)
    return -1;
  *out = v->data[i];
  return 0;
}

int vec_swap_remove(Vec *v, size_t i) {
  if (v->data == NULL) {
    return -1;
  }

  if (i >= v->len) {
    return -1;
  }

  v->data[i] = v->data[--v->len];
  return 0;
};

int vec_shrink_to_fit(Vec *v) {
  if (v->len == v->cap) {
    return 0;
  }
  if (v->len == 0) {
    return 0;
  }
  int *copy = realloc(v->data, sizeof(int) * v->len);
  if (copy == NULL) {
    return -1;
  }

  v->data = copy;
  v->cap = v->len;

  return 0;
};

size_t vec_cap(Vec *v) { return v->cap; }
