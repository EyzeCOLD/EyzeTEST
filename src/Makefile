### MSTR TEST

MSTR_TEST := mstr_test.out
MSTR_ASAN := mstr_test_asan.out

MSTR_SRCS := mstr_test.c \
		mstr.c \
		eyzelib.c \
		str_util.c

### STRV TEST

STRV_TEST := strv_test.out
STRV_ASAN := strv_test_asan.out

STRV_SRCS := strv_test.c \
			 strv.c \
			 mstr.c \
			 eyzelib.c \
			 str_util.c

### PL TEST

PL_TEST := pl_test.out
PL_ASAN := pl_test_asan.out

PL_SRCS := path_list_test.c \
		   mstr.c \
		   path_list.c \
		   eyzelib.c \
		   str_util.c

###

CC := cc
CFLAGS := -Wall -Wextra -Werror -std=c17 -O0 -ggdb
VG := valgrind --track-origins=yes --leak-check=full --show-leak-kinds=all -q
ASAN := -fsanitize=address

###

all: mstr_asan strv_asan pl_asan

vg: mstr_test strv_test pl_test

# MSTR

mstr_test: $(MSTR_TEST)
	$(VG) ./$(MSTR_TEST)

$(MSTR_TEST): $(MSTR_SRCS)
	$(CC) $(CFLAGS) $(MSTR_SRCS) -o $(MSTR_TEST)

mstr_asan: $(MSTR_ASAN)
	./$(MSTR_ASAN)

$(MSTR_ASAN): $(MSTR_SRCS)
	$(CC) $(CFLAGS) $(ASAN) $(MSTR_SRCS) -o $(MSTR_ASAN)

# STRV

strv_test: $(STRV_TEST)
	$(VG) ./$(STRV_TEST)

$(STRV_TEST): $(STRV_SRCS)
	$(CC) $(CFLAGS) $(STRV_SRCS) -o $(STRV_TEST)

strv_asan: $(STRV_ASAN)
	./$(STRV_ASAN)

$(STRV_ASAN): $(STRV_SRCS)
	$(CC) $(CFLAGS) $(ASAN) $(STRV_SRCS) -o $(STRV_ASAN)

# PATH_LIST

pl_test: $(PL_TEST)
	$(VG) ./$(PL_TEST)

$(PL_TEST): $(PL_SRCS)
	$(CC) $(CFLAGS) $(PL_SRCS) -o $(PL_TEST)

pl_asan: $(PL_ASAN)
	./$(PL_ASAN)

$(PL_ASAN): $(PL_SRCS)
	$(CC) $(CFLAGS) $(ASAN) $(PL_SRCS) -o $(PL_ASAN)
#

clean:
	@echo didnt do no thing

fclean:
	rm -rf *.out

re: fclean all

.PHONY: clean fclean re all mstr_test mstr_asan strv_test strv_asan pl_test pl_asan
