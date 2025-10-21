/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evassili <evassili@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/12 17:26:31 by evassili          #+#    #+#             */
/*   Updated: 2025/10/21 20:39:24 by evassili         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_builtin(char **args)
{
	if (!args || !args[0])
		return (0);
	if (ft_strncmp(args[0], "exit", 5) == 0)
		return (1);
	if (ft_strncmp(args[0], "pwd", 4) == 0)
		return (1);
	if (ft_strncmp(args[0], "env", 4) == 0)
		return (1);
	if (ft_strncmp(args[0], "echo", 5) == 0)
		return (1);
	if (ft_strncmp(args[0], "cd", 3) == 0)
		return (1);
	if (ft_strncmp(args[0], "export", 7) == 0)
		return (1);
	if (ft_strncmp(args[0], "unset", 6) == 0)
		return (1);
	return (0);
}

int	execute_builtin(char **args, t_shell *shell)
{
	if (ft_strncmp(args[0], "exit", 5) == 0)
	{
		if (builtin_exit(args, shell) == 1)
			return (1);
		else
			return (0);
	}
	if (ft_strncmp(args[0], "pwd", 4) == 0)
		return (builtin_pwd(args));
	if (ft_strncmp(args[0], "env", 4) == 0)
		return (builtin_env(args, shell));
	if (ft_strncmp(args[0], "echo", 5) == 0)
		return (builtin_echo(args));
	if (ft_strncmp(args[0], "cd", 3) == 0)
		return (builtin_cd(args, shell));
	if (ft_strncmp(args[0], "export", 7) == 0)
		return (builtin_export(args, shell));
	if (ft_strncmp(args[0], "unset", 6) == 0)
		return (builtin_unset(args, shell));
	return (0);
}

static int	save_fds(int saved[2])
{
	saved[0] = dup(STDIN_FILENO);
	saved[1] = dup(STDOUT_FILENO);
	if (saved[0] < 0 || saved[1] < 0)
	{
		perror("dup");
		return (-1);
	}
	return (0);
}

void	execute(t_token *tokens, t_shell *shell)
{
	int	exit_code;
	int	saved_fds[2];

	if (!tokens || !tokens->args || tokens->count == 0)
		return ;
	if (is_builtin(tokens->args))
	{
		if (save_fds(saved_fds) < 0)
			return ;
		if (apply_redirections(tokens->redirs, shell) < 0)
		{
			restore_fds(saved_fds);
			shell->exit_code = 1;
			return ;
		}
		exit_code = execute_builtin(tokens->args, shell);
		restore_fds(saved_fds);
	}
	else
		exit_code = execute_external(tokens->args, shell, tokens->redirs);
	shell->exit_code = exit_code;
}
