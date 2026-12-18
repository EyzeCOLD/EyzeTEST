#include "mstr.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "eyzelib.h"

int main(void) {
	setbuf(stdout, NULL);
	printf("\033[1;30;43m mstr test \033[0m\n");
	// create & destroy
	{
		char   *cs = "hello";
		t_mstr *ms = mstr_create(cs);
		ezl_assert(ms->len == strlen(cs));
		ezl_assert(strcmp(ms->data, cs) == 0);
		ezl_assert(ms->data != cs);
		mstr_destroy(&ms);
		ezl_assert(ms == NULL);
	}
	{
		char   *cs = "";
		t_mstr *ms = mstr_create(cs);
		ezl_assert(ms->len == strlen(cs));
		ezl_assert(strcmp(ms->data, cs) == 0);
		ezl_assert(ms->data != cs);
		mstr_destroy(&ms);
		ezl_assert(ms == NULL);
	}
	{
		t_mstr *ms = mstr_create(NULL);
		ezl_assert(ms == NULL);
	}
	// dup
	{
		char   *cs = "boblerone";
		size_t	len = strlen(cs);
		t_mstr *ms = mstr_create(cs);
		ezl_assert(ms != NULL);
		t_mstr *dup = mstr_dup(ms);
		ezl_assert(dup != NULL);
		ezl_assert(strcmp(dup->data, cs) == 0);
		ezl_assert(dup->data != cs);
		ezl_assert(dup->data != ms->data);
		ezl_assert(dup->len == len);
		mstr_destroy(&ms);
		mstr_destroy(&dup);
		ezl_assert(ms == NULL);
		ezl_assert(dup == NULL);
	}
	{
		t_mstr *dup = mstr_dup(NULL);
		ezl_assert(dup == NULL);
	}
	// append_len
	{
		char   *cs1 = "harry";
		char   *cs2 = "barry";
		size_t	cs2len = strlen(cs2);
		size_t	len = cs2len + strlen(cs1);
		t_mstr *ms = mstr_create(cs1);
		ezl_assert(ms != NULL);
		ezl_assert(strcmp(ms->data, cs1) == 0);

		char join[100];
		join[0] = '\0';
		strcat(join, cs1);
		strcat(join, cs2);

		t_mstr *mapp = mstr_append_len(ms, cs2, cs2len);
		ezl_assert(ms != NULL);
		ezl_assert(mapp != NULL);
		ezl_assert(strcmp(mapp->data, join) == 0);
		ezl_assert(ms == mapp);
		ezl_assert(ms->len == len);
		ezl_assert(mapp->len == len);

		mstr_destroy(&ms);
		mapp = NULL;
		ezl_assert(ms == NULL);
	}
	{
		char   *cs = "harry";
		size_t	len = strlen(cs);
		t_mstr *ms = mstr_create(cs);
		ezl_assert(ms != NULL);
		ezl_assert(strcmp(ms->data, cs) == 0);
		ezl_assert(mstr_append_len(ms, NULL, 0) != NULL);
		ezl_assert(strcmp(ms->data, cs) == 0);
		ezl_assert(ms->len == len);
		mstr_destroy(&ms);
		ezl_assert(ms == NULL);
	}
	// append
	{
		char   *cs1 = "harry";
		char   *cs2 = "barry";
		t_mstr *ms = mstr_create(cs1);
		ezl_assert(ms != NULL);
		ezl_assert(strcmp(ms->data, cs1) == 0);

		char join[100];
		join[0] = '\0';
		strcat(join, cs1);
		strcat(join, cs2);
		size_t len = strlen(join);

		t_mstr *mapp = mstr_append(ms, cs2);
		ezl_assert(ms != NULL);
		ezl_assert(mapp != NULL);
		ezl_assert(strcmp(mapp->data, join) == 0);
		ezl_assert(ms == mapp);
		ezl_assert(ms->len == len);
		ezl_assert(mapp->len == len);

		mstr_destroy(&ms);
		mapp = NULL;
		ezl_assert(ms == NULL);
	}
	{
		char   *cs = "harry";
		t_mstr *ms = mstr_create(cs);
		ezl_assert(ms != NULL);
		ezl_assert(strcmp(ms->data, cs) == 0);
		ezl_assert(mstr_append(ms, NULL) != NULL);
		ezl_assert(strcmp(ms->data, cs) == 0);
		mstr_destroy(&ms);
		ezl_assert(ms == NULL);
	}
	// appendm
	{
		char   *cs1 = "harry";
		char   *cs2 = "barry";
		t_mstr *ms1 = mstr_create(cs1);
		t_mstr *ms2 = mstr_create(cs2);
		ezl_assert(ms1 != NULL);
		ezl_assert(ms2 != NULL);
		ezl_assert(strcmp(ms1->data, cs1) == 0);
		ezl_assert(strcmp(ms2->data, cs2) == 0);

		char join[100];
		join[0] = '\0';
		strcat(join, cs1);
		strcat(join, cs2);
		size_t len = strlen(join);

		t_mstr *mapp = mstr_appendm(ms1, ms2);
		ezl_assert(ms1 != NULL);
		ezl_assert(mapp != NULL);
		ezl_assert(strcmp(mapp->data, join) == 0);
		ezl_assert(ms1 == mapp);
		ezl_assert(ms1->len == len);
		ezl_assert(mapp->len == len);

		mstr_destroy(&ms1);
		mstr_destroy(&ms2);
		mapp = NULL;
		ezl_assert(ms1 == NULL);
		ezl_assert(ms2 == NULL);
	}
	{
		char   *cs = "harry";
		t_mstr *ms = mstr_create(cs);
		ezl_assert(ms != NULL);
		ezl_assert(strcmp(ms->data, cs) == 0);
		ezl_assert(mstr_appendm(ms, NULL) != NULL);
		ezl_assert(strcmp(ms->data, cs) == 0);
		mstr_destroy(&ms);
		ezl_assert(ms == NULL);
	}
	// join
	{
		char   *cs1 = "Martti";
		char   *cs2 = " Ahtisaari";
		t_mstr *ms1 = mstr_create(cs1);
		t_mstr *ms2 = mstr_create(cs2);
		ezl_assert(ms1 != NULL);
		ezl_assert(ms2 != NULL);
		t_mstr *mj = mstr_join(ms1, ms2);
		ezl_assert(mj != NULL);

		char join[100];
		join[0] = '\0';
		strcat(join, cs1);
		strcat(join, cs2);
		size_t len = strlen(join);

		ezl_assert(strcmp(join, mj->data) == 0);
		ezl_assert(mj->len == len);
		ezl_assert(strcmp(cs1, ms1->data) == 0);
		ezl_assert(strcmp(cs2, ms2->data) == 0);

		mstr_destroy(&mj);
		ezl_assert(mj == NULL);
		ezl_assert(ms1 != NULL);
		ezl_assert(ms2 != NULL);
		mstr_destroy(&ms1);
		mstr_destroy(&ms2);
		ezl_assert(ms1 == NULL);
		ezl_assert(ms2 == NULL);
	}
	{
		char   *cs = "banglobena";
		size_t	len = strlen(cs);
		t_mstr *ms = mstr_create(cs);
		ezl_assert(strcmp(cs, ms->data) == 0);
		t_mstr *mj1 = mstr_join(ms, NULL);
		t_mstr *mj2 = mstr_join(NULL, ms);
		ezl_assert(mj1 != NULL);
		ezl_assert(mj2 != NULL);
		ezl_assert(mj1 != mj2);
		ezl_assert(mj1 != ms);
		ezl_assert(mj2 != ms);
		ezl_assert(strcmp(cs, mj1->data) == 0);
		ezl_assert(strcmp(cs, mj2->data) == 0);
		ezl_assert(mj1->len == len);
		ezl_assert(mj2->len == len);
		mstr_destroy(&ms);
		mstr_destroy(&mj1);
		mstr_destroy(&mj2);
		ezl_assert(ms == NULL);
		ezl_assert(mj1 == NULL);
		ezl_assert(mj2 == NULL);
	}
	{
		t_mstr *ms = mstr_join(NULL, NULL);
		ezl_assert(ms == NULL);
	}
	// csubstr
	{
		char   *cs = "kissankarva";
		t_mstr *sub = mstr_csubstr(cs, 3, 5);
		ezl_assert(sub != NULL);
		ezl_assert(memcmp(cs + 3, sub->data, 5) == 0);
		ezl_assert(sub->data[sub->len] == '\0');
		ezl_assert(sub->len == 5);
		mstr_destroy(&sub);
		ezl_assert(sub == NULL);
	}
	{
		t_mstr *sub = mstr_csubstr("hello", 10000000, 5);
		ezl_assert(sub != NULL);
		ezl_assert(sub->len == 0);
		ezl_assert(sub->data[sub->len] == '\0');
		mstr_destroy(&sub);
		ezl_assert(sub == NULL);
	}
	{
		char   *cs = "kissa";
		t_mstr *sub = mstr_csubstr(cs, 0, 10000000);
		ezl_assert(sub != NULL);
		ezl_assert(sub->len == strlen(cs));
		ezl_assert(sub->data[sub->len] == '\0');
		ezl_assert(strcmp(cs, sub->data) == 0);
		mstr_destroy(&sub);
		ezl_assert(sub == NULL);
	}
	{ ezl_assert(mstr_csubstr(NULL, 1, 14) == NULL); }
	// substr
	{
		char   *cs = "kissankarva";
		t_mstr *ms = mstr_create(cs);
		t_mstr *sub = mstr_substr(ms, 3, 5);
		ezl_assert(sub != NULL);
		ezl_assert(memcmp(cs + 3, sub->data, 5) == 0);
		ezl_assert(sub->data[sub->len] == '\0');
		ezl_assert(sub->len == 5);
		mstr_destroy(&ms);
		mstr_destroy(&sub);
		ezl_assert(ms == NULL);
		ezl_assert(sub == NULL);
	}
	{ ezl_assert(mstr_substr(NULL, 3, 8) == NULL); }
	printf("\033[32m> ALL OK\033[0m\n");
	exit(EXIT_SUCCESS);
}
