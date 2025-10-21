# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: evassili <evassili@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/10/12 14:49:29 by evassili          #+#    #+#              #
#    Updated: 2025/10/18 14:02:15 by evassili         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = minishell

SRCS_DIR = srcs
LIBFT_DIR = $(SRCS_DIR)/libft
OBJS_DIR = objs

SRCS = $(filter-out $(LIBFT_DIR)/%.c, $(wildcard $(SRCS_DIR)/*.c))
LIBFT_SRCS = $(wildcard $(LIBFT_DIR)/*.c)

ALL_SRCS = $(SRCS) $(LIBFT_SRCS)
OBJS = $(patsubst $(SRCS_DIR)/%.c, $(OBJS_DIR)/%.o, $(ALL_SRCS))

CC = gcc
CFLAGS = -Wall -Wextra -Werror -I includes
LDFLAGS = -lreadline

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LDFLAGS) -o $(NAME)

$(OBJS_DIR)/%.o: $(SRCS_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJS_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
