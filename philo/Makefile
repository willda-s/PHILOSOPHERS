
NAME = philo

INCLUDE = -Iincludes

PHILO_DIR = src/

PHILO_FILES = 	ft_atoui.c\
				ft_fork.c\
				ft_time.c\
				init.c\
				main.c\
				parsing.c\
				routine.c\
				utils.c\
				check_death.c

UTILS = 

MAKEFLAGS += --no-print-directory

CC	= cc
CFLAGS	= -Wall -Wextra -Werror -MMD -g3

FILE =	$(addprefix $(PHILO_DIR), $(PHILO_FILES))
		
OBJ_DIR = obj/

OBJ = $(addprefix $(OBJ_DIR), $(FILE:.c=.o))
DEPD = $(addprefix $(OBJ_DIR), $(FILE:.c=.d))

all: banner $(NAME)

$(NAME): $(OBJ)
		$(CC) $(CFLAGS) $(OBJ) -o $(NAME)
		@echo "$(GREEN)🏮​ PHILO compilation done ! $(RESET)"

$(OBJ_DIR)%.o: %.c Makefile
			@mkdir -p $(dir $@)
			@$(CC) $(CFLAGS) $(INCLUDE) -c $< -o $@

-include $(DEPD)

clean:
	rm -rf $(OBJ_DIR)

fclean:	clean
	rm -f $(NAME)      

re: fclean all

banner:
	@clear
	@echo "$(PURPLE_DARK)▐▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▌$(RESET)"
	@echo "$(PURPLE_DARK)▐   *   *    *  *     *   *    *   *     *    *      * ▌$(RESET)"
	@echo "$(PURPLE_DARK)▐  *   *  $(PURPLE_LIGHT)██▓███   ██░ ██  ██▓ ██▓   * ▒█████  *    *$(PURPLE_DARK)  ▌$(RESET)"
	@echo "$(PURPLE_DARK)▐  *      $(PURPLE_LIGHT)▓██░  ██▒▓██░ ██▒▓██▒▓██▒ *  ▒██▒  ██▒ *   $(PURPLE_DARK)* ▌$(RESET)"
	@echo "$(PURPLE_DARK)▐     *   $(PURPLE_LIGHT)▓██░ ██▓▒▒██▀▀██░▒██▒▒██░    ▒██░  ██▒  *  $(PURPLE_DARK)  ▌$(RESET)"
	@echo "$(PURPLE_DARK)▐  *   *  $(PURPLE_LIGHT)▒██▄█▓▒ ▒░▓█ ░██ ░██░▒██░ *  ▒██   ██░ *  *$(PURPLE_DARK)  ▌$(RESET)"
	@echo "$(PURPLE_DARK)▐     *   $(PURPLE_LIGHT)▒██▒ ░  ░░▓█▒░██▓░██░░██████▒░ ████▓▒░   *$(PURPLE_DARK)   ▌$(RESET)"
	@echo "$(PURPLE_DARK)▐   *     $(PURPLE_LIGHT)▒▓▒░ ░  ░ ▒ ░░▒░▒░▓  ░ ▒░▓  ░░ ▒░▒░▒░ *   $(PURPLE_DARK) * ▌$(RESET)"
	@echo "$(PURPLE_DARK)▐  *   *  $(PURPLE_LIGHT)░▒ ░  *   ▒ ░▒░ ░ ▒ ░░ ░ ▒  ░  ░ ▒ ▒░    *$(PURPLE_DARK)   ▌$(RESET)"
	@echo "$(PURPLE_DARK)▐      *  $(PURPLE_LIGHT)░░     *  ░  ░░ ░ ▒ ░  ░ ░ * ░ ░ ░ ▒      *$(PURPLE_DARK)  ▌$(RESET)"
	@echo "$(PURPLE_DARK)▐   *     *    *  $(PURPLE_LIGHT)░  ░  ░ ░   *  ░  ░    ░ ░    * $(PURPLE_DARK) *   ▌$(RESET)"
	@echo "$(PURPLE_DARK)▐▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▌$(RESET)"



.PHONY: all clean fclean re banner

.SILENT:

BLUE = \033[34m
GREEN = \033[32m
RED = \033[31m
YELLOW = \033[33m
RESET = \033[0m
BOLD = \033[1m
GREEN_DARKER = \033[2;32m
GREEN_LIGHT = \033[;32m
RESET = \033[0m
PURPLE = \033[35m
RED_DARK = \033[38;5;124m
RED_LIGHT = \033[38;5;203m
PURPLE_DARK = \033[38;5;54m
PURPLE_LIGHT = \033[38;5;135m