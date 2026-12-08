# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: dcharbon <dcharbon@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/11/27 14:37:46 by dcharbon          #+#    #+#              #
#    Updated: 2026/11/27 16:11:09 by dcharbon         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CC = cc
CFLAGS = -Wall -Wextra -Werror

NAME = push_swap

LIBFT_DIR = libft
LIBFT = $(LIBFT_DIR)/libft.a

INCLUDES = -Iinclude -I$(LIBFT_DIR)

SRC = src/adaptive/choose_strategy.c \
	src/adaptive/disorder.c \
	src/app/app_error.c \
	src/app/app_cleanup.c \
	src/app/app_init.c \
	src/app/app_prepare.c \
	src/app/app_run.c \
	src/bench/bench_counters.c \
	src/bench/bench_operations.c \
	src/bench/bench_report.c \
	src/main.c \
	src/ops/ops_push.c \
	src/ops/ops_revrotate.c \
	src/ops/ops_rotate.c \
	src/ops/ops_swap.c \
	src/parsing/parse_arguments.c \
	src/parsing/parse_build_a.c \
	src/parsing/parse_int.c \
	src/parsing/parse_options.c \
	src/parsing/parse_tokens.c \
	src/parsing/parse_unique.c \
	src/rank/rank_normalize.c \
	src/sort/complex/sort_complex.c \
	src/sort/complex/sort_complex_cost.c \
	src/sort/complex/sort_complex_exect.c \
	src/sort/complex/sort_complex_rotate.c \
	src/sort/complex/sort_complex_target.c \
	src/sort/complex/sort_complex_utils.c \
	src/sort/medium/sort_medium.c \
	src/sort/medium/sort_medium_utils.c \
	src/sort/simple/sort_simple.c \
	src/stack/stack_create.c \
	src/stack/stack_free.c \
	src/stack/stack_queries.c

OBJS = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJS) $(LIBFT)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $(NAME)

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

%.o: %.c $(wildcard include/*.h) $(LIBFT_DIR)/libft.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJS)
	$(MAKE) -C $(LIBFT_DIR) clean

fclean: clean
	rm -f $(NAME)
	$(MAKE) -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all clean fclean re