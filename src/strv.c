#include "strv.h"

#include <string.h>

#include "str_util.h"

t_strv strv_from_cstr(const char *cstr) {
	t_strv sv = {.len = 0, .data = NULL};
	if (cstr == NULL)
		return sv;
	sv.len = strlen(cstr);
	sv.data = cstr;
	return sv;
}

t_strv strv_from_mstr(t_mstr *ms) {
	t_strv sv = {.len = 0, .data = NULL};
	if (ms == NULL)
		return sv;
	sv.len = ms->len;
	sv.data = ms->data;
	return sv;
}

t_strv strv_slice_cstr(const char *cstr, size_t offset, size_t len) {
	t_strv sv = {.len = 0, .data = NULL};
	if (cstr == NULL)
		return sv;
	size_t cslen = strlen(cstr);
	clamp_len_and_offset(cslen, &offset, &len);
	sv.len = len;
	sv.data = cstr + offset;
	return sv;
}

t_strv strv_slice_mstr(t_mstr *ms, size_t offset, size_t len) {
	t_strv sv = {.len = 0, .data = NULL};
	if (ms == NULL)
		return sv;
	clamp_len_and_offset(ms->len, &offset, &len);
	sv.len = len;
	sv.data = ms->data + offset;
	return sv;
}
