CC = gcc
CFLAGS = -Wall -Wextra -Werror -Iinclude
LDFLAGS = -lpthread

SRC = src/main.c src/philos.c src/args.c src/errors.c src/utils.c \
      src/routine.c src/monitor.c src/init.c
OBJ = $(SRC:.c=.o)

all: philo

philo: $(OBJ)
	$(CC) -o $@ $^ $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@


fclean: clean
	rm -f philo
clean:
	rm -f $(OBJ) philo
re: fclean all