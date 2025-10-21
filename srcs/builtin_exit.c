/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_exit.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evassili <evassili@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/21 20:15:00 by evassili          #+#    #+#             */
/*   Updated: 2025/10/21 20:34:40 by evassili         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	is_numeric(char *str)
{
	int	i;

	i = 0;
	if (str[i] == '+' || str[i] == '-')
		i++;
	if (!str[i])
		return (0);
	while (str[i])
	{
		if (!ft_isdigit(str[i]))
			return (0);
		i++;
	}
	return (1);
}

static void	exit_with_error(char *arg, t_shell *shell)
{
	write(STDERR_FILENO, "exit\n", 5);
	write(STDERR_FILENO, "minishell: exit: ", 17);
	write(STDERR_FILENO, arg, ft_strlen(arg));
	write(STDERR_FILENO, ": numeric argument required\n", 28);
	free_env(shell->env);
	clear_history();
	exit(2);
}

int	builtin_exit(char **args, t_shell *shell)
{
	int	exit_code;

	if (!args[1])
	{
		printf("exit\n");
		exit_code = shell->exit_code;
		free_env(shell->env);
		clear_history();
		exit(exit_code % 256);
	}
	else if (!is_numeric(args[1]))
		exit_with_error(args[1], shell);
	else if (args[2])
	{
		printf("exit\n");
		write(STDERR_FILENO, "minishell: exit: too many arguments\n", 36);
		return (1);
	}
	exit_code = ft_atoi(args[1]);
	printf("exit\n");
	free_env(shell->env);
	clear_history();
	exit(exit_code % 256);
}
