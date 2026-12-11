### MSTR TEST

MSTR_TEST := mstr_test.out
MSTR_ASAN := mstr_test_asan.out

MSTR_SRCS := mstr_test.c \
		mstr.c \
		strv.c \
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
###

CC := cc
CFLAGS := -Wall -Wextra -Werror -std=c17 -g
VG := valgrind --track-origins=yes --leak-check=full --show-leak-kinds=all
ASAN := -fsanitize=address

###

all: mstr_test strv_test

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

#

clean:
	@echo didnt do no thing

fclean:
	rm -rf $(MSTR_TEST)
	rm -rf $(MSTR_ASAN)
	rm -rf $(STRV_TEST)
	rm -rf $(STRV_ASAN)

re: fclean all

.PHONY: clean fclean re all mstr_test mstr_asan strv_test strv_asan
