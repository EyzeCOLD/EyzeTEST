#include "str_util.h"

#include <stdint.h>

size_t next_pow2(size_t n) {
	if (n < 8)
		return 8;
	n |= n >> 1;
	n |= n >> 2;
	n |= n >> 4;
	n |= n >> 8;
	n |= n >> 16;
	n |= n >> 32;
	if (n + 1 != 0)
		n++;
	return n;
}

void clamp_len_and_offset(size_t maxlen, size_t *offset, size_t *len) {
	if (*offset > SIZE_MAX - *len)
		*len = SIZE_MAX - *offset;

	if (*offset > maxlen) {
		*offset = maxlen;
		*len = 0;
	} else if (*offset + *len > maxlen)
		*len = maxlen - *offset;
}
