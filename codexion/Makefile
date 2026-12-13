NAME = codexion
CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread

SRCS = coders/codexion.c \
	coders/manager/arguments.c \
	coders/manager/create_manager.c \
	coders/heap/heap.c \
	coders/heap/heap_utils.c \
	coders/monitor/monitor.c \
	coders/time/time.c \
	coders/printf_secure/sprint.c \
	coders/simulation/simulation.c \
	coders/simulation/coder_moves.c \
	coders/simulation/coder_routine.c \
	coders/simulation/dongle_access.c \
	coders/simulation/dongle_actions.c \
	coders/simulation/simulation_wait.c \
	coders/misc/is_end.c \
	coders/misc/ft_calloc.c \
	coders/free/free.c

OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c coders/codexion.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
