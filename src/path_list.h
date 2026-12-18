#ifndef PATH_LIST_H
#define PATH_LIST_H
#define PATH_LIST_INIT_CAP 64
#include <stdint.h>

#include "mstr.h"

/**
 * List of paths. Paths are stored as mutable strings, so it's a list of lists
 * of characters. But then again, what isn't?
 * - cap 	capacity of the list
 * - len 	number of elements in the list
 * - paths 	the elements themselves
 */
typedef struct s_path_list {
	size_t	 cap;
	size_t	 len;
	t_mstr **paths;
} t_path_list;

/**
 * Creates a new list of paths. Must be destroyed with path_list_destroy.
 * Don't call mstr_destroy on individual elements in the list or you'll get into
 * trouble.
 * Returns a pointer to the newly created list on success or NULL in case of
 * error.
 */
t_path_list *path_list_create(void);

/**
 * Free the memory of the list and all the mutable strings in it. Also sets the
 * pointer to NULL.
 */
void path_list_destroy(t_path_list **pl);

/**
 * Append mutable string path at the end of list pl as a deep copy.
 * Returns pointer to pl on success or NULL in case of error.
 */
t_path_list *path_list_append(t_path_list *pl, const t_mstr *path);

/**
 * Create a mutable string object from all paths stored in path_list pl,
 * separated by sep. Sep can be set to NULL to have no separator.
 * Returns pointer to the new mutable string on success or NULL in case of
 * error.
 */
t_mstr *path_list_to_mstr(t_path_list *pl, const char *sep);

#endif
