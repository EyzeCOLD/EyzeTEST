NAME := mstr_test.out

SRCS := mstr_test.c \
		mstr.c \
		strv.c \
		eyzelib.c \
		str_util.c

CC := cc
CFLAGS := -Wall -Wextra -Werror -std=c17 -g

###

all: $(NAME)

$(NAME): $(SRCS)
	$(CC) $(CFLAGS) $(SRCS) -o $(NAME)

clean:
	@echo didnt do no thing

fclean:
	rm -rf $(NAME)

re: fclean all

.PHONY: clean fclean re
