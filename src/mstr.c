#include "mstr.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "eyzelib.h"
#include "str_util.h"

t_mstr *mstr_create(const char *cstr) {
	if (cstr == NULL)
		return NULL;
	return mstr_csubstr(cstr, 0, strlen(cstr));
}

void mstr_destroy(t_mstr **ms) {
	if (ms == NULL || *ms == NULL)
		return;
	if ((*ms)->data != NULL)
		EZL_FREE((*ms)->data);
	EZL_FREE(*ms);
}

t_mstr *mstr_dup(t_mstr *src) {
	if (src == NULL)
		return NULL;
	return mstr_csubstr(src->data, 0, src->len);
}

t_mstr *mstr_append(t_mstr *ms, const char *cs) {
	if (ms == NULL)
		return NULL;
	if (cs == NULL)
		return ms;

	const size_t cslen = strlen(cs);

	if (ms->len + cslen > ms->cap) {
		if (ms->cap <= SIZE_MAX >> 1)
			ms->cap <<= 1;
		else
			ms->cap = SIZE_MAX;
		char *tmp = realloc(ms->data, ms->cap);
		if (tmp == NULL) {
			mstr_destroy(&ms);
			return NULL;
		}
		ms->data = tmp;
	}
	memcpy(ms->data + ms->len, cs, cslen);
	ms->len += cslen;
	ms->data[ms->len] = '\0';

	return ms;
}

t_mstr *mstr_join(t_mstr *ms1, t_mstr *ms2) {
	if (ms1 == NULL)
		return mstr_dup(ms2);
	if (ms2 == NULL)
		return mstr_dup(ms1);

	t_mstr *ms = (t_mstr *)malloc(sizeof(t_mstr));
	if (ms == NULL)
		return NULL;

	ms->len = ms1->len + ms2->len;
	ms->cap = next_pow2(ms->len);
	ms->data = (char *)malloc(ms->cap * sizeof(char));
	if (ms->data == NULL) {
		EZL_FREE(ms);
		return NULL;
	}
	memcpy(ms->data, ms1->data, ms1->len);
	memcpy(ms->data + ms1->len, ms2->data, ms2->len);
	ms->data[ms->len] = '\0';

	return ms;
}

t_mstr *mstr_csubstr(const char *cstr, size_t offset, size_t len) {
	if (cstr == NULL)
		return NULL;

	clamp_len_and_offset(strlen(cstr), &offset, &len);

	t_mstr *ms = (t_mstr *)malloc(sizeof(t_mstr));
	if (ms == NULL)
		return NULL;

	ms->len = len;
	ms->cap = next_pow2(ms->len);
	ms->data = (char *)malloc(ms->cap * sizeof(char));
	if (ms->data == NULL) {
		EZL_FREE(ms);
		return NULL;
	}
	memcpy(ms->data, cstr + offset, ms->len);
	ms->data[len] = '\0';
	return ms;
}

t_mstr *mstr_substr(t_mstr *src, size_t offset, size_t len) {
	return mstr_csubstr(src->data, offset, len);
}
