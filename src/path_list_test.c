#include "path_list.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "eyzelib.h"
#include "mstr.h"

int main(void) {
	setbuf(stdout, NULL);
	printf("\033[1;30;43m path_list test \033[0m\n");

	// create and destroy
	{
		t_path_list *pl = path_list_create();
		ezl_assert(pl != NULL);
		ezl_assert(pl->cap == PATH_LIST_INIT_CAP);
		ezl_assert(pl->len == 0);
		ezl_assert(pl->paths != NULL);
		path_list_destroy(&pl);
		ezl_assert(pl == NULL);
	}
	// append
	{
		t_path_list *pl = path_list_create();
		ezl_assert(pl != NULL);
		t_mstr *ms = mstr_create("Hello");
		ezl_assert(ms != NULL);
		t_path_list *pa = path_list_append(pl, ms);
		ezl_assert(pa != NULL);
		ezl_assert(pl == pa);
		ezl_assert(pa->paths[0] != ms);
		ezl_assert(pa->len == 1);
		ezl_assert(pa->cap == PATH_LIST_INIT_CAP);
		ezl_assert(strcmp(pa->paths[0]->data, ms->data) == 0);
		mstr_destroy(&ms);
		path_list_destroy(&pl);
	}
	{
		t_path_list *pl = path_list_create();
		ezl_assert(pl != NULL);
		t_mstr *ms = mstr_create("Hello");
		ezl_assert(ms != NULL);
		t_path_list *pa = NULL;
		for (size_t i = 0; i <= PATH_LIST_INIT_CAP; i++) {
			pa = path_list_append(pl, ms);
			ezl_assert(pa != NULL);
			ezl_assert(pl == pa);
			ezl_assert(pa->paths[i] != ms);
			ezl_assert(strcmp(pa->paths[i]->data, ms->data) == 0);
			ezl_assert(pa->len == i + 1);
		}
		ezl_assert(pa->cap == 2 * PATH_LIST_INIT_CAP);
		mstr_destroy(&ms);
		path_list_destroy(&pl);
	}
	{
		t_path_list *pl = path_list_create();
		ezl_assert(pl != NULL);
		t_path_list *pa = path_list_append(pl, NULL);
		ezl_assert(pa != NULL);
		ezl_assert(pl == pa);
		ezl_assert(pl->len == 0);
		ezl_assert(pl->cap == PATH_LIST_INIT_CAP);
		path_list_destroy(&pl);
	}
	// path_list_to_mstr
	{
		const char	*sep = " -- ";
		t_path_list *pl = path_list_create();
		ezl_assert(pl != NULL);
		t_mstr *ms = mstr_create("Hello");
		ezl_assert(ms != NULL);
		t_mstr *mapp = mstr_dup(ms);
		ezl_assert(mapp != NULL);
		ezl_assert(path_list_append(pl, ms) != NULL);
		ezl_assert(mstr_append(mapp, sep) != NULL);
		mstr_destroy(&ms);
		ms = mstr_create("World");
		ezl_assert(ms != NULL);
		ezl_assert(path_list_append(pl, ms) != NULL);
		ezl_assert(mstr_appendm(mapp, ms) != NULL);
		ezl_assert(mstr_append(mapp, sep) != NULL);
		mstr_destroy(&ms);
		ms = mstr_create("!");
		ezl_assert(ms != NULL);
		ezl_assert(path_list_append(pl, ms) != NULL);
		ezl_assert(mstr_appendm(mapp, ms) != NULL);
		mstr_destroy(&ms);
		t_mstr *list = path_list_to_mstr(pl, sep);
		ezl_assert(list != NULL);
		ezl_assert(list->len == mapp->len);
		ezl_assert(strcmp(list->data, mapp->data) == 0);
		path_list_destroy(&pl);
		mstr_destroy(&mapp);
		mstr_destroy(&list);
		ezl_assert(pl == NULL);
		ezl_assert(mapp == NULL);
		ezl_assert(list == NULL);
	}
	{
		t_path_list *pl = path_list_create();
		ezl_assert(pl != NULL);
		t_mstr *ms = path_list_to_mstr(pl, " ");
		ezl_assert(ms != NULL);
		ezl_assert(strcmp(ms->data, "") == 0);
		ezl_assert(ms->len == 0);
		path_list_destroy(&pl);
		mstr_destroy(&ms);
		ezl_assert(pl == NULL);
		ezl_assert(ms == NULL);
	}

	printf("\033[32m> ALL OK\033[0m\n");
	exit(EXIT_SUCCESS);
}
