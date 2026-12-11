#ifndef STRV_H
#define STRV_H
#include <stddef.h>

#include "mstr.h"

typedef struct s_strv {
		size_t		len;
		const char *data;
} t_strv;

t_strv strv_from_cstr(const char *cstr);

t_strv strv_from_mstr(t_mstr *ms);

t_strv strv_slice_cstr(const char *cstr, size_t offset, size_t len);

t_strv strv_slice_mstr(t_mstr *ms, size_t offset, size_t len);

#endif
