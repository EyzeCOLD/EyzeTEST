#include "mstr.h"

#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

int main(void) {
	setbuf(stdout, NULL);
	// create & destroy
	{
		char   *cs = "hello";
		t_mstr *ms = mstr_create(cs);
		assert(ms->len == strlen(cs));
		assert(strcmp(ms->data, cs) == 0);
		assert(ms->data != cs);
		mstr_destroy(&ms);
		assert(ms == NULL);
	}
	{
		char   *cs = "";
		t_mstr *ms = mstr_create(cs);
		assert(ms->len == strlen(cs));
		assert(strcmp(ms->data, cs) == 0);
		assert(ms->data != cs);
		mstr_destroy(&ms);
		assert(ms == NULL);
	}
	{
		t_mstr *ms = mstr_create(NULL);
		assert(ms == NULL);
	}
	// dup
	{
		char   *cs = "boblerone";
		t_mstr *ms = mstr_create(cs);
		assert(ms != NULL);
		t_mstr *dup = mstr_dup(ms);
		assert(dup != NULL);
		assert(strcmp(dup->data, cs) == 0);
		assert(dup->data != cs);
		assert(dup->data != ms->data);
		mstr_destroy(&ms);
		mstr_destroy(&dup);
		assert(ms == NULL);
		assert(dup == NULL);
	}
	{
		t_mstr *dup = mstr_dup(NULL);
		assert(dup == NULL);
	}
	// append
	{
		char   *cs1 = "harry";
		char   *cs2 = "barry";
		t_mstr *ms1 = mstr_create(cs1);
		assert(ms1 != NULL);
		assert(strcmp(ms1->data, cs1) == 0);
		t_mstr *ms2 = mstr_create(cs2);
		assert(ms2 != NULL);
		assert(strcmp(ms2->data, cs2) == 0);

		char join[11];
		join[0] = '\0';
		strcat(join, cs1);
		strcat(join, cs2);

		t_mstr *mapp = mstr_append(ms1, ms2);
		assert(ms1 != NULL);
		assert(ms2 != NULL);
		assert(mapp != NULL);
		assert(strcmp(mapp->data, join) == 0);
		assert(ms1 == mapp);

		mstr_destroy(&ms1);
		mstr_destroy(&ms2);
		mapp = NULL;
		assert(ms1 == NULL);
		assert(ms2 == NULL);
	}
}
