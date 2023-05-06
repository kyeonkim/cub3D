# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: kyeonkim <kyeonkim@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2023/05/06 15:32:20 by kyeonkim          #+#    #+#              #
#    Updated: 2023/05/06 15:32:21 by kyeonkim         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = cub3D

SRCS = cub3D.c src/raycasting.c src/ft_cub_atoi.c src/bfs.c src/build_map.c \
		src/check_element.c src/check_map.c src/cub3D_utils.c \
		src/list.c src/draw.c src/hook.c

OBJS = $(SRCS:.c=.o)

CC = cc
CFLAGS = -g -Wall -Werror -Wextra #-fsanitize=address -g3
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