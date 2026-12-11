#ifndef PATH_LIST_H
#define PATH_LIST_H
#define PATH_LIST_INIT_CAP 64
#include <stdint.h>

typedef struct s_path_list {
	size_t cap;
	size_t len;
	char **paths;
} t_path_list;

int	 path_list_init(t_path_list *pl);
int	 path_list_add(t_path_list *pl, const char *path);
void path_list_destroy(t_path_list *pl);

#endif
