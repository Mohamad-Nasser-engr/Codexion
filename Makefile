# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: monasser <monasser@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/01/27 15:04:07 by monasser          #+#    #+#              #
#    Updated: 2026/02/03 11:20:27 by monasser         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = codexion

CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread

SRCS = coders/main.c coders/utils.c coders/threads.c coders/thread_utils.c coders/scheduler.c coders/scheduler_utils.c

OBJS = $(SRCS:.c=.o)

VALUES = 10 250 10 20 10 10 10 fifo

.c.o:
	$(CC) $(CFLAGS) -c $< -o $(<:.c=.o)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJS)

all: $(NAME)

run: $(NAME)
	./$(NAME) $(VALUES)

run-val: $(NAME)
	valgrind --leak-check=full ./$(NAME) $(VALUES)

clean:
	rm -rf $(OBJS)

fclean: clean
	rm -rf $(NAME)

re: fclean all

.PHONY: all clean fclean re bonus run run-val