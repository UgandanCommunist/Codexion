NAME    = codexion
CC      = cc
CFLAGS  = -Wall -Wextra -Werror -pthread -I.
SRC     = src/garbage_collection.c src/heap_utils.c src/heap_utils2.c \
          src/main.c src/parsing.c src/parsing_2.c src/routine.c \
          src/routine_2.c src/sim_utils.c src/thread_management.c \
          src/thread_management_2.c src/timers.c

OBJ = $(SRC:.c=.o)
RM  = rm -f

%.o: %.c codexion.h
	$(CC) $(CFLAGS) -c $< -o $@

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

all: $(NAME)

clean:
	$(RM) $(OBJ)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re