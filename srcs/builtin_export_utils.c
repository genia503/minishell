/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_export_utils.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evassili <evassili@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 21:30:38 by evassili          #+#    #+#             */
/*   Updated: 2025/10/13 21:31:00 by evassili         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	find_var_index(char *var, t_shell *shell)
{
	int		i;
	char	*equal;
	size_t	len;

	equal = ft_strchr(var, '=');
	if (!equal)
		len = ft_strlen(var);
	else
		len = equal - var;
	i = 0;
	while (shell->env[i])
	{
		if (ft_strncmp(shell->env[i], var, len) == 0)
		{
			if (shell->env[i][len] == '=' || shell->env[i][len] == '\0')
				return (i);
		}
		i++;
	}
	return (-1);
}

static char	**realloc_env(t_shell *shell)
{
	char	**new_env;
	int		i;
	int		size;

	size = 0;
	while (shell->env[size])
		size++;
	new_env = malloc(sizeof(char *) * (size + 2));
	if (!new_env)
		return (NULL);
	i = 0;
	while (i < size)
	{
		new_env[i] = shell->env[i];
		i++;
	}
	new_env[i] = NULL;
	free(shell->env);
	return (new_env);
}

static int	add_new_var(char *new_var, t_shell *shell)
{
	char	**temp_env;
	int		index;

	temp_env = realloc_env(shell);
	if (!temp_env)
		return (free(new_var), 1);
	shell->env = temp_env;
	index = 0;
	while (shell->env[index])
		index++;
	shell->env[index] = new_var;
	shell->env[index + 1] = NULL;
	return (0);
}

int	add_or_update_var(char *arg, t_shell *shell)
{
	int		index;
	char	*new_var;

	index = find_var_index(arg, shell);
	new_var = ft_strdup(arg);
	if (!new_var)
		return (1);
	if (index != -1)
	{
		free(shell->env[index]);
		shell->env[index] = new_var;
	}
	else
		return (add_new_var(new_var, shell));
	return (0);
}
