# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: xin-jili <xin-jili@student.42kl.edu.my>    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/10/12 11:18:39 by xin-jili          #+#    #+#              #
#    Updated: 2026/12/16 23:51:59 by xin-jili         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = push_swap

CC = cc
CCFLAGS = -Wall -Wextra -Werror
RM = rm
RMFLAG = -rf

SRC_DIR = src
OBJ_DIR = obj
INCLUDES = includes

SRC := 01_parsing.c \
        02_parsing_utils.c \
        03_create_index_stacks.c \
        04_create_stacks_utils.c \
        05_sort_array_utils.c \
        06_operations_push.c \
        07_operations_reverse_rotate.c \
        08_operations_rotate.c \
        09_operations_swap.c \
        10_compute_disorder.c \
        20_simple_algo.c \
        30_medium_algo.c \
        31_medium_algo_utils.c \
        40_complex_algo.c \
        50_adaptive_algo.c \
        51_small_num_algo.c \
        60_algo_utils.c \
        70_bench.c \
        00_main.c

SRC := $(SRC:%.c=$(SRC_DIR)/%.c)
OBJ := $(SRC:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

LIBFT_PATH = ./libft
LIBFT = $(LIBFT_PATH)/libft.a

all: $(NAME)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(INCLUDES)/push_swap.h | $(OBJ_DIR)
	$(CC) $(CCFLAGS) -I$(INCLUDES) -I$(LIBFT_PATH) -c $< -o $@

$(NAME): $(LIBFT) $(OBJ)
	$(CC) $(CCFLAGS) $(OBJ) $(LIBFT) -o $@

$(LIBFT):
	make -C $(LIBFT_PATH) all

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

clean:
	make -C $(LIBFT_PATH) clean
	$(RM) $(RMFLAG) $(OBJ_DIR)

fclean: clean
	make -C $(LIBFT_PATH) fclean
	$(RM) $(RMFLAG) $(NAME)

re: fclean all

.PHONY: all clean fclean re
