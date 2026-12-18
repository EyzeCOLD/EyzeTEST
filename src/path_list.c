#include "path_list.h"

#include <stdlib.h>
#include <string.h>

#include "eyzelib.h"

t_path_list *path_list_create(void) {
	t_path_list *pl = (t_path_list *)malloc(sizeof(t_path_list));
	if (pl == NULL)
		return NULL;

	pl->cap = PATH_LIST_INIT_CAP;
	pl->len = 0;
	pl->paths = (t_mstr **)calloc(pl->cap, sizeof(t_mstr *));
	if (pl->paths == NULL) {
		ezl_free(pl);
		return NULL;
	}
	return pl;
}

void path_list_destroy(t_path_list **pl) {
	if (pl == NULL || *pl == NULL)
		return;
	if ((*pl)->paths != NULL) {
		for (size_t i = 0; i < (*pl)->len; i++)
			mstr_destroy(&((*pl)->paths[i]));
		ezl_free((*pl)->paths);
	}
	ezl_free(*pl);
}

t_path_list *path_list_append(t_path_list *pl, const t_mstr *path) {
	if (path == NULL)
		return pl;

	if (pl->len + 1 > pl->cap) {
		if (pl->cap > SIZE_MAX / 2)
			pl->cap = SIZE_MAX;
		else
			pl->cap <<= 1;

		t_mstr **tmp =
			(t_mstr **)realloc(pl->paths, pl->cap * sizeof(t_mstr *));
		if (tmp == NULL) {
			path_list_destroy(&pl);
			return NULL;
		}
		pl->paths = tmp;
	}
	t_mstr *p = mstr_dup(path);
	if (p == NULL) {
		path_list_destroy(&pl);
		return (NULL);
	}
	pl->paths[pl->len] = p;
	pl->len++;
	return pl;
}

t_mstr *path_list_to_mstr(t_path_list *pl, const char *sep) {
	if (pl == NULL)
		return NULL;
	t_mstr *ms = mstr_create("");
	if (ms == NULL)
		return NULL;
	if (sep == NULL)
		sep = "";
	size_t seplen = strlen(sep);
	for (size_t i = 0; i < pl->len; i++) {
		if (mstr_appendm(ms, pl->paths[i]) == NULL)
			return NULL;
		if (i + 1 < pl->len && seplen)
			if (mstr_append_len(ms, sep, seplen) == NULL)
				return NULL;
	}
	return ms;
}
