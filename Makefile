# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: lbalderr <lbalderr@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/12/01 14:24:34 by lbalderr          #+#    #+#              #
#    Updated: 2026/12/04 11:25:49 by lbalderr         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME		= codexion

CC			= cc
CFLAGS		= -Wall -Wextra -Werror -pthread
LDFLAGS		= -pthread

SRC_DIR		= src
OBJ_DIR		= obj
INC_DIR		= includes

SRCS		= $(SRC_DIR)/main.c \
			  $(SRC_DIR)/parse_args.c \
			  $(SRC_DIR)/time_utils.c \
			  $(SRC_DIR)/heap.c \
			  $(SRC_DIR)/heap_sift.c \
			  $(SRC_DIR)/heap_cmp.c \
			  $(SRC_DIR)/init.c \
			  $(SRC_DIR)/cleanup.c \
			  $(SRC_DIR)/sim_state.c \
			  $(SRC_DIR)/coder_state.c \
			  $(SRC_DIR)/logger.c \
			  $(SRC_DIR)/dongle.c \
			  $(SRC_DIR)/dongle_pair.c \
			  $(SRC_DIR)/coders.c \
			  $(SRC_DIR)/monitor.c \
			  $(SRC_DIR)/threads.c

HEADERS 	= $(INC_DIR)/heap.h $(INC_DIR)/codexion.h

OBJS		= $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(LDFLAGS) $(OBJS) -o $(NAME)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(HEADERS)
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -I$(INC_DIR) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
