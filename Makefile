NAME = cub3D

SRCS = cub3D.c raycasting.c

OBJS = $(SRCS:.c=.o)

CC = cc
CFLAGS = -Wall -Werror -Wextra
INCLUDE = -I /usr/local/include
LIBR = -L /usr/local/lib
MLXFLAGS = -lmlx -framework OpenGL -framework AppKit

LIBFT = ./lib/libft.a
LIB_DIR = ./lib

all:	$(NAME)

$(NAME):	$(LIBFT) $(OBJS)
	cp $(LIBFT) ./$(NAME)
	$(CC) $(CFLAGS) $(INCLUDE) $(LIBR) $(MLXFLAGS) $(OBJS) $(LIBFT) -o $@

$(LIBFT) :
	make -C $(LIB_DIR) all

%.o:	%.c
	$(CC) $(CFLAGS) -c $< -o $@ -I ./include

.PHONY: clean fclean re
clean:
	make -C $(LIB_DIR) clean
	rm -rf $(OBJS)

fclean:	clean
	make -C $(LIB_DIR) fclean
	rm -rf $(NAME)

re:
	make fclean
	make all