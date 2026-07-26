NAME = kha_shell

CC = cc
CFLAGS = -Wall -Wextra -Werror

INCLUDE = include

SRC = src/main.c \
	src/lexer.c \
	src/parser.c \
	src/env_resolver.c \
	src/executor.c \
	src/builtins.c \
	src/signals.c \
	src/utils.c

OBJ = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -I$(INCLUDE) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re