#ifndef STR_UTIL_H
#define STR_UTIL_H
#include <stddef.h>

/**
 * Returns the next power of 2 that is equal to or greater than n, but always
 * atleast 8.
 * eg. next_pow2(25) == 32, next_pow2(1) == 8
 */
size_t next_pow2(size_t n);

/**
 * Clamps offset and len so that:
 * offset + len <= SIZE_MAX
 * offset <= maxlen
 * len <= maxlen - offset
 */
void clamp_len_and_offset(size_t maxlen, size_t *offset, size_t *len);

#endif
