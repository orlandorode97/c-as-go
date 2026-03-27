#ifndef VEC_H
#define VEC_H

#include <stddef.h>

typedef struct {
    int    *data;
    size_t  len;
    size_t  cap;
} Vec;

Vec    vec_create(void);
void   vec_destroy(Vec *v);
int    vec_push(Vec *v, int value);   // retorna 0 ok, -1 error
int    vec_get(const Vec *v, size_t i, int *out);
int    vec_swap_remove(Vec *v, size_t i);
int    vec_shrink_to_fit(Vec *v);
size_t vec_cap(Vec *v);

#endif
