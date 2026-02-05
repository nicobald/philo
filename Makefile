NAME	:= philo
CC		:= gcc
CFLAGS	:= -Wall -Wextra -Werror -pthread
INCLUDES:= -Iinclude

SRCS	:= src/main.c \
			src/utils.c \
			src/parse.c \
			src/time.c \
			src/state.c \
			src/log.c \
			src/init.c \
			src/philo.c

OBJS	:= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
