# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: kyeonkim <kyeonkim@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2023/05/16 14:10:55 by kyeonkim          #+#    #+#              #
#    Updated: 2023/05/16 14:11:00 by kyeonkim         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = libft.a
CC = cc
CFLAGS = -Wall -Wextra -Werror
SRCS = get_next_line.c get_next_line_utils.c ft_split.c ft_memset.c ft_strlen.c \
		ft_strncmp.c ft_isdigit.c ft_strdup.c ft_memcmp.c
OBJS = $(SRCS:.c=.o)

$(NAME) : $(OBJS)
	ar rcs $(NAME) $^

%.o : %.c
	$(CC) $(CFLAGS) -c $< -o $@ -I ../include

all: $(NAME)

clean:
	rm -f $(OBJS)

fclean: 
	make clean
	rm -f $(NAME)

re:
	make fclean
	make all

.PHONY: all clean fclean re