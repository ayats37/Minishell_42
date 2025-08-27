NAME = minishell

CC = cc
CFLAGS = -Wall -Wextra -Werror \
	-I. \
	-Iinclude \
	-I/Users/taya/goinfre/homebrew/opt/readline/include

LIBFT_DIR = ./libft
LIBFT = $(LIBFT_DIR)/libft.a

SRCS = \
	main.c \
	parsing/handler.c parsing/tokenizer.c parsing/handle_word.c parsing/join.c \
	parsing/checker.c parsing/cmd_redir.c parsing/cmd_redir2.c \
	builtins/echo.c builtins/pwd.c builtins/cd.c builtins/builtin.c builtins/exit.c \
	builtins/unset.c builtins/env.c builtins/export.c \
	expand/expand.c expand/expand2.c expand/expand_heredoc.c expand/split_expand.c \
	operation/heredoc.c operation/pipe_fork.c operation/pipe2.c operation/pipe.c operation/process_heredoc.c operation/redir.c \
	free/free.c free/free2.c \
	execution/cmd.c execution/env_list.c execution/env_list2.c execution/exec.c execution/check_path.c execution/execute_cmd.c \
	utils/utils.c utils/utils2.c utils/utils3.c utils/utils4.c

OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS) $(LIBFT)
	$(CC) $(CFLAGS) -L/Users/taya/goinfre/homebrew/opt/readline/lib -lreadline $(OBJS) $(LIBFT) -o $(NAME)

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

%.o: %.c minishell.h 
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) 
	$(MAKE) clean -C $(LIBFT_DIR)

fclean: clean
	rm -f $(NAME)
	$(MAKE) fclean -C $(LIBFT_DIR)

re: fclean all

.PHONY: all clean fclean re
