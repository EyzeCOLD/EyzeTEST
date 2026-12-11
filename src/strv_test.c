#include "strv.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "mstr.h"

#define my_assert(expr)                                    \
	do {                                                   \
		if (!(expr)) {                                     \
			fprintf(stderr,                                \
					"\033[31m%s:%d: %s: Assertion `" #expr \
					"\' failed.\033[0m\n",                 \
					__FILE__, __LINE__, __FUNCTION__);     \
			exit(EXIT_FAILURE);                            \
		}                                                  \
	} while (0)

int main(void) {
	setbuf(stdout, NULL);
	printf("\033[1;30;43m strv test \033[0m\n");
	// from_cstr, from_mstr
	{
		const char *cs = "ApulantA";
		size_t		cslen = strlen(cs);
		t_strv		cstrv = strv_from_cstr(cs);
		my_assert(cstrv.data == cs);
		my_assert(cstrv.len == cslen);
		t_mstr *ms = mstr_create(cs);
		my_assert(ms != NULL);
		t_strv mstrv = strv_from_mstr(ms);
		my_assert(mstrv.data == ms->data);
		my_assert(mstrv.len == ms->len);
		my_assert(strcmp(cstrv.data, mstrv.data) == 0);
		mstr_destroy(&ms);
		my_assert(ms == NULL);
	}
	{
		t_strv cstrv = strv_from_cstr(NULL);
		t_strv mstrv = strv_from_mstr(NULL);
		my_assert(cstrv.data == NULL);
		my_assert(mstrv.data == NULL);
		my_assert(cstrv.len == 0);
		my_assert(mstrv.len == 0);
	}
	// cstr slices
	{
		const char *cs = "ravintola";
		size_t		len = strlen(cs);

		t_strv cslice = strv_slice_cstr(cs, 5, 4);
		my_assert(cslice.data == cs + 5);
		my_assert(cslice.len == 4);

		cslice = strv_slice_cstr(cs, 0, 0);
		my_assert(cslice.data == cs);
		my_assert(cslice.len == 0);

		// len and offset clamping
		cslice = strv_slice_cstr(cs, len, 3);
		my_assert(cslice.data == cs + len);
		my_assert(cslice.len == 0);

		cslice = strv_slice_cstr(cs, 100, 12);
		my_assert(cslice.data == cs + len);
		my_assert(cslice.len == 0);

		cslice = strv_slice_cstr(cs, 0, 38);
		my_assert(cslice.data == cs);
		my_assert(cslice.len == len);

		cslice = strv_slice_cstr(cs, 6, 6);
		my_assert(cslice.data == cs + 6);
		my_assert(cslice.len == len - 6);
	}
	// mstr slices
	{
		const char *cs = "ravintola";
		t_mstr	   *ms = mstr_create(cs);
		my_assert(ms != NULL);

		t_strv cslice = strv_slice_mstr(ms, 5, 4);
		my_assert(cslice.data == ms->data + 5);
		my_assert(cslice.len == 4);

		cslice = strv_slice_mstr(ms, 0, 0);
		my_assert(cslice.data == ms->data);
		my_assert(cslice.len == 0);

		// len and offset clamping
		cslice = strv_slice_mstr(ms, ms->len, 3);
		my_assert(cslice.data == ms->data + ms->len);
		my_assert(cslice.len == 0);

		cslice = strv_slice_mstr(ms, 100, 12);
		my_assert(cslice.data == ms->data + ms->len);
		my_assert(cslice.len == 0);

		cslice = strv_slice_mstr(ms, 0, 38);
		my_assert(cslice.data == ms->data);
		my_assert(cslice.len == ms->len);

		cslice = strv_slice_mstr(ms, 6, 6);
		my_assert(cslice.data == ms->data + 6);
		my_assert(cslice.len == ms->len - 6);

		mstr_destroy(&ms);
		my_assert(ms == NULL);
	}
	printf("\033[32m> ALL OK\033[0m\n");
	exit(EXIT_SUCCESS);
}
