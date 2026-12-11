#include "mstr.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
	printf("\033[1;30;43m mstr test \033[0m\n");
	// create & destroy
	{
		char   *cs = "hello";
		t_mstr *ms = mstr_create(cs);
		my_assert(ms->len == strlen(cs));
		my_assert(strcmp(ms->data, cs) == 0);
		my_assert(ms->data != cs);
		mstr_destroy(&ms);
		my_assert(ms == NULL);
	}
	{
		char   *cs = "";
		t_mstr *ms = mstr_create(cs);
		my_assert(ms->len == strlen(cs));
		my_assert(strcmp(ms->data, cs) == 0);
		my_assert(ms->data != cs);
		mstr_destroy(&ms);
		my_assert(ms == NULL);
	}
	{
		t_mstr *ms = mstr_create(NULL);
		my_assert(ms == NULL);
	}
	// dup
	{
		char   *cs = "boblerone";
		t_mstr *ms = mstr_create(cs);
		my_assert(ms != NULL);
		t_mstr *dup = mstr_dup(ms);
		my_assert(dup != NULL);
		my_assert(strcmp(dup->data, cs) == 0);
		my_assert(dup->data != cs);
		my_assert(dup->data != ms->data);
		mstr_destroy(&ms);
		mstr_destroy(&dup);
		my_assert(ms == NULL);
		my_assert(dup == NULL);
	}
	{
		t_mstr *dup = mstr_dup(NULL);
		my_assert(dup == NULL);
	}
	// append
	{
		char   *cs1 = "harry";
		char   *cs2 = "barry";
		t_mstr *ms1 = mstr_create(cs1);
		my_assert(ms1 != NULL);
		my_assert(strcmp(ms1->data, cs1) == 0);

		char join[100];
		join[0] = '\0';
		strcat(join, cs1);
		strcat(join, cs2);

		t_mstr *mapp = mstr_append(ms1, cs2);
		my_assert(ms1 != NULL);
		my_assert(mapp != NULL);
		my_assert(strcmp(mapp->data, join) == 0);
		my_assert(ms1 == mapp);

		mstr_destroy(&ms1);
		mapp = NULL;
		my_assert(ms1 == NULL);
	}
	{
		char   *cs = "harry";
		t_mstr *ms = mstr_create(cs);
		my_assert(ms != NULL);
		my_assert(strcmp(ms->data, cs) == 0);
		my_assert(mstr_append(ms, NULL) != NULL);
		my_assert(strcmp(ms->data, cs) == 0);
		mstr_destroy(&ms);
		my_assert(ms == NULL);
	}
	// join
	{
		char   *cs1 = "Martti";
		char   *cs2 = " Ahtisaari";
		t_mstr *ms1 = mstr_create(cs1);
		t_mstr *ms2 = mstr_create(cs2);
		my_assert(ms1 != NULL);
		my_assert(ms2 != NULL);
		t_mstr *mj = mstr_join(ms1, ms2);
		my_assert(mj != NULL);

		char join[100];
		join[0] = '\0';
		strcat(join, cs1);
		strcat(join, cs2);

		my_assert(strcmp(join, mj->data) == 0);
		my_assert(strcmp(cs1, ms1->data) == 0);
		my_assert(strcmp(cs2, ms2->data) == 0);

		mstr_destroy(&mj);
		my_assert(mj == NULL);
		my_assert(ms1 != NULL);
		my_assert(ms2 != NULL);
		mstr_destroy(&ms1);
		mstr_destroy(&ms2);
		my_assert(ms1 == NULL);
		my_assert(ms2 == NULL);
	}
	{
		char   *cs = "banglobena";
		t_mstr *ms = mstr_create(cs);
		my_assert(strcmp(cs, ms->data) == 0);
		t_mstr *mj1 = mstr_join(ms, NULL);
		t_mstr *mj2 = mstr_join(NULL, ms);
		my_assert(mj1 != NULL);
		my_assert(mj2 != NULL);
		my_assert(mj1 != mj2);
		my_assert(mj1 != ms);
		my_assert(mj2 != ms);
		my_assert(strcmp(cs, mj1->data) == 0);
		my_assert(strcmp(cs, mj2->data) == 0);
		mstr_destroy(&ms);
		mstr_destroy(&mj1);
		mstr_destroy(&mj2);
		my_assert(ms == NULL);
		my_assert(mj1 == NULL);
		my_assert(mj2 == NULL);
	}
	{
		t_mstr *ms = mstr_join(NULL, NULL);
		my_assert(ms == NULL);
	}
	// csubstr
	{
		char   *cs = "kissankarva";
		t_mstr *sub = mstr_csubstr(cs, 3, 5);
		my_assert(sub != NULL);
		my_assert(memcmp(cs + 3, sub->data, 5) == 0);
		my_assert(sub->data[sub->len] == '\0');
		my_assert(sub->len == 5);
		mstr_destroy(&sub);
		my_assert(sub == NULL);
	}
	{
		t_mstr *sub = mstr_csubstr("hello", 10000000, 5);
		my_assert(sub != NULL);
		my_assert(sub->len == 0);
		my_assert(sub->data[sub->len] == '\0');
		mstr_destroy(&sub);
		my_assert(sub == NULL);
	}
	{
		char   *cs = "kissa";
		t_mstr *sub = mstr_csubstr(cs, 0, 10000000);
		my_assert(sub != NULL);
		my_assert(sub->len == strlen(cs));
		my_assert(sub->data[sub->len] == '\0');
		my_assert(strcmp(cs, sub->data) == 0);
		mstr_destroy(&sub);
		my_assert(sub == NULL);
	}
	// substr
	{
		char   *cs = "kissankarva";
		t_mstr *ms = mstr_create(cs);
		t_mstr *sub = mstr_substr(ms, 3, 5);
		my_assert(sub != NULL);
		my_assert(memcmp(cs + 3, sub->data, 5) == 0);
		my_assert(sub->data[sub->len] == '\0');
		my_assert(sub->len == 5);
		mstr_destroy(&ms);
		mstr_destroy(&sub);
		my_assert(ms == NULL);
		my_assert(sub == NULL);
	}
	printf("\033[32m> ALL OK\033[0m\n");
	exit(EXIT_SUCCESS);
}
