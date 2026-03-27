#include "sb.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DEFAULT_CAP 4

struct StringBuilder {
  char *data;
  size_t len;
  size_t cap;
};

StringBuilder *sb_create(void) {
  StringBuilder *sb = malloc(sizeof(StringBuilder));
  sb->len = 0;
  sb->data = malloc(sizeof(char) * DEFAULT_CAP);
  if (!sb->data) {
    free(sb);
    return NULL;
  }
  sb->cap = DEFAULT_CAP;
  sb->data[0] = '\0';
  return sb;
}

void sb_destroy(StringBuilder *b) {
  if (b->data == NULL)
    return;
  free(b->data);
  b->data = NULL;
  return;
}

int sb_append(StringBuilder *b, const char *c) {
  size_t len = strlen(c);
  size_t len_total = b->len + len + 1;
  if (b->cap < len_total) {
    size_t new_cap = b->cap == 0 ? DEFAULT_CAP : b->cap * 2;
    while (new_cap < len_total)
      new_cap = new_cap * 2;
    char *t = realloc(b->data, sizeof(char) * new_cap);
    if (t == NULL) {
      return -1;
    }
    b->data = t;
    b->cap = new_cap;
  }

  memcpy(b->data + b->len, c, len + 1);
  b->len += len;
  return 0;
}

const char *sb_str(const StringBuilder *b) { return b->data; }

size_t sb_len(const StringBuilder *b) { return b->len; }
void sb_reset(StringBuilder *sb) {
  sb->len = 0;
  sb->data[0] = '\0';
}

int sb_append_char(StringBuilder *b, char c) {
  char tmp[2] = {c, '\0'};
  return sb_append(b, tmp);
}
