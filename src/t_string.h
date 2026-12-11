#ifndef T_STRING_H
#define T_STRING_H
#include <stddef.h>
#include <stdint.h>

typedef struct s_string {
	size_t cap;
	size_t len;
	char  *data;
} t_string;

t_string *t_string_create(const char *str);
void	  t_string_destroy(t_string **str);

#endif
