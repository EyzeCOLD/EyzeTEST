#include "t_string.h"

#include <stdlib.h>
#include <string.h>

static size_t next_pow2(size_t n) {
	if (n < 8)
		return 8;
	n--;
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

t_string *t_string_create(const char *str) {
	t_string *ret;

	ret = (t_string *)malloc(sizeof(t_string));
	if (!ret)
		return NULL;

	ret->len = strlen(str);
	ret->cap = next_pow2()
}
