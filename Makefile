NAME = cub3D

SRCS = cub3D.c raycasting.c

OBJS = $(SRCS:.c=.o)

CC = cc
CFLAGS = -Wall -Werror -Wextra
INCLUDE = -I /usr/local/include
LIBR = -L /usr/local/lib
MLXFLAGS = -lmlx -framework OpenGL -framework AppKit

all:	$(NAME)

$(NAME):	$(OBJS)
	$(CC) $(CFLAGS) $(INCLUDE) $(LIBR) $(MLXFLAGS) $(OBJS) -o $@

%.o:	%.c
	$(CC) $(CFLAGS) -c $< -o $@

.PHONY: clean fclean re
clean:
	rm -rf $(OBJS)

fclean:	clean
	rm -rf $(NAME)

re:
	make fclean
	make all