#ifndef MSTR_H
#define MSTR_H
#include <stddef.h>

typedef struct s_mstr {
		size_t cap;
		size_t len;
		char  *data;
} t_mstr;

/**
 * Creates a new mutable string object from a cstring str.
 * On success returns a pointer to the new t_mstr on the heap.
 * Allocated memory must be freed with mstr_destroy().
 * On failure returns NULL.
 */
t_mstr *mstr_create(const char *cstr);

/**
 * Frees the memory used by mutable string object s.
 */
void mstr_destroy(t_mstr **mstr);

/**
 * Constructs a new mutable string object from another one.
 * Otherwise the same as mstr_create().
 */
t_mstr *mstr_dup(t_mstr *src);

/**
 * Appends the cstring cs at the end of mutable string ms.
 * On success returns pointer to ms.
 * If the reallocaiton of ms's memory fails, ms is freed and the function
 * returns NULL.
 */
t_mstr *mstr_append(t_mstr *ms, const char *cs);

/**
 * Constructs a new mutable string object by concatenating the data of ms1 and
 * ms2.
 * Otherwise the same as mstr_create().
 */
t_mstr *mstr_join(t_mstr *ms1, t_mstr *ms2);

/**
 * Creates a new mutable string object as a substring of given cstring.
 */
t_mstr *mstr_csubstr(const char *cstr, size_t offset, size_t len);

/**
 * Creates a new mutable string object as a substring of a given mstring.
 */
t_mstr *mstr_substr(t_mstr *src, size_t offset, size_t len);

#endif
