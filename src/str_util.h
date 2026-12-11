#ifndef STR_UTIL_H
#define STR_UTIL_H
#include <stddef.h>

size_t next_pow2(size_t n);

void clamp_len_and_offset(size_t maxlen, size_t *offset, size_t *len);

#endif
