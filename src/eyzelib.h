#ifndef EYZELIB_H
#define EYZELIB_H
#include <stdio.h>
#include <stdlib.h>

// Free and set the pointer to NULL with one macro
#define ezl_free(ptr) \
	do {              \
		free(ptr);    \
		ptr = NULL;   \
	} while (0)

// assert, but RED
#define ezl_assert(expr)                                   \
	do {                                                   \
		if (!(expr)) {                                     \
			fprintf(stderr,                                \
					"\033[31m%s:%d: %s: Assertion `" #expr \
					"\' failed.\033[0m\n",                 \
					__FILE__, __LINE__, __FUNCTION__);     \
			abort();                                       \
		}                                                  \
	} while (0)

#endif
