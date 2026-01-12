NAME        = philo
CC          = cc
CFLAGS      = -Wall -Wextra -Werror -pthread -g
INCLUDES    = -I$(INC_DIR)

SRC_DIR     = srcs
OBJ_DIR     = obj
INC_DIR     = includes

SRCS        = $(SRC_DIR)/main.c \
              $(SRC_DIR)/simulation.c \
              $(SRC_DIR)/monitor.c \
              $(SRC_DIR)/philosopher.c \
              $(SRC_DIR)/actions.c \
              $(SRC_DIR)/state.c \
              $(SRC_DIR)/time.c \
              $(SRC_DIR)/parsing.c \
              $(SRC_DIR)/io.c \
              $(SRC_DIR)/init.c

OBJS        = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRCS))
DEPS        = $(INC_DIR)/philo.h

GREEN       = \033[0;32m
YELLOW      = \033[0;33m
RESET       = \033[0m

.PHONY: all clean fclean re

all: $(NAME)

$(NAME): $(OBJS)
	@echo "$(YELLOW)Linking $(NAME)...$(RESET)"
	@$(CC) $(CFLAGS) $(OBJS) -o $(NAME)
	@echo "$(GREEN)✓ $(NAME) compiled successfully!$(RESET)"

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(DEPS)
	@mkdir -p $(dir $@)
	@echo "$(YELLOW)Compiling: $<$(RESET)"
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	@rm -rf $(OBJ_DIR)
	@echo "$(GREEN)✓ Objects removed$(RESET)"

fclean: clean
	@rm -f $(NAME)
	@echo "$(GREEN)✓ Executable removed$(RESET)"

re: fclean all
