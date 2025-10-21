/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evassili <evassili@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/12 14:49:00 by evassili          #+#    #+#             */
/*   Updated: 2025/10/21 20:22:46 by evassili         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	restore_fds(int saved[2])
{
	dup2(saved[0], STDIN_FILENO);
	dup2(saved[1], STDOUT_FILENO);
	close(saved[0]);
	close(saved[1]);
}

static int	init_shell(t_shell *shell, char **envp)
{
	shell->env = dup_env(envp);
	if (!shell->env)
		return (0);
	shell->exit_code = 0;
	return (1);
}

static int	process_line(char *line, t_shell *shell)
{
	t_pipeline	*pipeline;

	if (has_unclosed_quote(line))
	{
		write(STDERR_FILENO, "minishell: syntax error: unclosed quote\n", 41);
		shell->exit_code = 2;
		return (1);
	}
	pipeline = parse_pipeline(line, shell);
	if (!pipeline)
	{
		shell->exit_code = 1;
		return (1);
	}
	execute_line(pipeline, shell);
	free_pipeline(pipeline);
	return (0);
}

static void	read_loop(t_shell *shell)
{
	char	*line;

	while (1)
	{
		setup_signals_interactive();
		line = readline("minishell> ");
		if (!line)
		{
			printf("exit\n");
			break ;
		}
		if (*line)
		{
			add_history(line);
			process_line(line, shell);
		}
		free(line);
	}
}

int	main(int argc, char **argv, char **envp)
{
	t_shell	shell;

	(void)argc;
	(void)argv;
	if (!init_shell(&shell, envp))
		return (1);
	read_loop(&shell);
	free_env(shell.env);
	clear_history();
	return (0);
}
