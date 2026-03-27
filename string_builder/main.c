#include "sb.h"
#include <stdio.h>

int main(void) {
  StringBuilder *sb = sb_create();

  sb_append(sb, "hola");
  sb_append(sb, " ");
  sb_append(sb, "mundo");
  printf("%s\n", sb_str(sb));  // "hola mundo"
  printf("%zu\n", sb_len(sb)); // 10

  sb_reset(sb);
  printf("%s\n", sb_str(sb));  // ""
  printf("%zu\n", sb_len(sb)); // 0

  sb_append_char(sb, 'A');
  printf("%s\n", sb_str(sb)); // "A"

  sb_destroy(sb);
  return 0;
}
