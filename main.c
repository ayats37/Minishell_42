/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: taya <taya@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/09 15:45:13 by ouel-afi          #+#    #+#             */
/*   Updated: 2025/07/28 22:28:20 by taya             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_token	*tokenize_input(char *input)
{
	t_lexer	*lexer;
	t_token	*token;
	t_token	*token_list;

	lexer = NULL;
	token = NULL;
	token_list = NULL;
	lexer = initialize_lexer(input);
	while (lexer->position < lexer->length)
	{
		token = get_next_token(lexer);
		if (!token)
			continue ;
		token->type = token_type(token);
		append_token(&token_list, token);
	}
	free_lexer(lexer);
	return (token_list);
}

int	validate_and_process_tokens(t_token **token_list, t_env *env_list,
		int last_exit_status)
{
	if (!*token_list)
		return (-1);
	if (check_errors(*token_list) == 1)
		return (258);
	expand_variables(token_list, env_list, last_exit_status);
	join_tokens(token_list);
	split_expanded_tokens(token_list);
	return (0);
}

int	execute_pipel(t_token *final_token, t_env **env_list, int *last_exit_status)
{
	if (process_heredoc(final_token, *env_list, *last_exit_status) == 0)
	{
		close_heredoc_fds(final_token);
		return (-1);
	}
	*last_exit_status = execute_cmds(final_token, env_list, last_exit_status);
	close_heredoc_fds(final_token);
	return (0);
}

void	process_input_line(char *input, t_env **env_list, int *last_exit_status)
{
	t_token	*token_list;
	t_token	*final_token;
	int		validation_result;

	final_token = NULL;
	token_list = NULL;
	token_list = tokenize_input(input);
	validation_result = validate_and_process_tokens(&token_list,
			*env_list, *last_exit_status);
	if (validation_result == -1)
	{
		free(input);
		return ;
	}
	if (validation_result == 258)
	{
		*last_exit_status = 258;
		free(input);
		free_token_list(token_list);
		return ;
	}
	final_token = get_cmd_and_redir(token_list);
	execute_pipel(final_token, env_list, last_exit_status);
}

int	main(int ac, char **av, char **env)
{
	int		last_exit_status;
	char	*input;
	t_env	*env_list;

	(void)ac;
	(void)av;
	last_exit_status = 0;
	input = NULL;
	env_list = init_env(env);
	setup_shell_signals();
	while (1)
	{
		input = get_user_input();
		if (!input)
			break ;
		process_input_line(input, &env_list, &last_exit_status);
	}
}
