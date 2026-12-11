#ifndef EYZELIB_H
#define EYZELIB_H

#define EZL_FREE(ptr) \
	do {              \
		free(ptr);    \
		ptr = NULL;   \
	} while (0)

#endif
