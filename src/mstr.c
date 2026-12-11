#include "mstr.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "eyzelib.h"
#include "str_util.h"

t_mstr *mstr_create(char *cstr) {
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

t_mstr *mstr_append(t_mstr *ms1, t_mstr *ms2) {
	if (ms1 == NULL)
		return NULL;
	if (ms2 == NULL)
		return ms1;

	const size_t olen = ms1->len;

	ms1->len += ms2->len;
	if (ms1->len > ms1->cap) {
		if (ms1->cap <= SIZE_MAX >> 1)
			ms1->cap <<= 1;
		else
			ms1->cap = SIZE_MAX;
		char *tmp = realloc(ms1->data, ms1->cap);
		if (tmp == NULL) {
			mstr_destroy(&ms1);
			return NULL;
		}
		ms1->data = tmp;
	}
	memcpy(ms1->data + olen, ms2->data, ms2->len + 1);
	return ms1;
}

// t_mstr *mstr_cappend(t_mstr *ms, const char *cs) {
// 	if (ms == NULL || cs == NULL)
// 		return NULL;
//
// 	const size_t olen = ms->len;
// 	const size_t cslen = strlen(cs);
//
// 	ms->len += cslen;
// 	if (ms->len > ms->cap) {
// 		if (ms->cap <= SIZE_MAX >> 1)
// 			ms->cap <<= 1;
// 		else
// 			ms->cap = SIZE_MAX;
// 		char *tmp = realloc(ms->data, ms->cap);
// 		if (tmp == NULL) {
// 			mstr_destroy(&ms);
// 			return NULL;
// 		}
// 		ms->data = tmp;
// 	}
// 	memcpy(ms->data + olen, cs, cslen + 1);
// 	return ms;
// }

t_mstr *mstr_join(t_mstr *ms1, t_mstr *ms2) {
	t_mstr *s = mstr_dup(ms1);
	if (s == NULL)
		return NULL;
	if (mstr_append(s, ms2) == NULL)
		return NULL;
	return s;
}

t_mstr *mstr_csubstr(char *cstr, size_t offset, size_t len) {
	if (cstr == NULL)
		return NULL;

	clamp_len_and_offset(strlen(cstr), &offset, &len);

	t_mstr *s = (t_mstr *)malloc(sizeof(t_mstr));
	if (s == NULL)
		return NULL;

	s->len = len;
	s->cap = next_pow2(s->len);
	s->data = (char *)malloc(s->cap * sizeof(char));
	if (s->data == NULL) {
		EZL_FREE(s);
		return NULL;
	}
	memcpy(s->data, cstr + offset, s->len);
	s->data[len] = '\0';
	return s;
}

t_mstr *mstr_substr(t_mstr *src, size_t offset, size_t len) {
	return mstr_csubstr(src->data, offset, len);
}
