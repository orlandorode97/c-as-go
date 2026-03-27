#ifndef SB_H
#define SB_H

#include <stddef.h>
struct StringBuilder;
typedef struct StringBuilder StringBuilder;



StringBuilder *sb_create(void);
void sb_destroy(StringBuilder *b);
int sb_append(StringBuilder *b, const char *);
int sb_append_char(StringBuilder *b, char );
const char *sb_str(const StringBuilder *b);
size_t sb_len(const StringBuilder *b);
void sb_reset(StringBuilder *b);

#endif
