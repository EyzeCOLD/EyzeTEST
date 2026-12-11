#include "strv.h"

#include <string.h>

#include "str_util.h"

t_strv strv_from_cstr(const char *cstr) {
	t_strv sv = {.len = strlen(cstr), .data = cstr};
	return sv;
}

t_strv strv_from_mstr(t_mstr *ms) {
	t_strv sv = {.len = ms->len, .data = ms->data};
	return sv;
}

t_strv strv_slice_cstr(const char *cstr, size_t offset, size_t len) {
	clamp_len_and_offset(strlen(cstr), &offset, &len);
	t_strv sv = {.len = len, .data = cstr + offset};
	return sv;
}

t_strv strv_slice_mstr(t_mstr *ms, size_t offset, size_t len) {
	clamp_len_and_offset(ms->len, &offset, &len);
	t_strv sv = {.len = len, .data = ms->data + offset};
	return sv;
}
