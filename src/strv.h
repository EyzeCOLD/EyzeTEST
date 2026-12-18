#ifndef STRV_H
#define STRV_H
#include <stddef.h>

#include "mstr.h"

/**
 * String view
 * - len	length of the view
 * - data	pointer to the string buffer
 */
typedef struct s_strv {
	size_t		len;
	const char *data;
} t_strv;

/**
 * Make a string view to a cstring
 */
t_strv strv_from_cstr(const char *cstr);

/**
 * Make a string view to a mutable string object
 */
t_strv strv_from_mstr(t_mstr *ms);

/**
 * Make a string view to a cstring, with an offset and set length
 * offset will be clamped to strlen(cstring)
 * len will be clamped to strlen(cstring) - offset
 */
t_strv strv_slice_cstr(const char *cstr, size_t offset, size_t len);

/**
 * Make a string view to a mutable string object, with an offset and set length
 * offset will be clamped to ms->len
 * len will be clamped to ms->len - offset
 */
t_strv strv_slice_mstr(t_mstr *ms, size_t offset, size_t len);

#endif
