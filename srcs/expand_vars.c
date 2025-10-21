/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_vars.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evassili <evassili@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/12 20:41:17 by evassili          #+#    #+#             */
/*   Updated: 2025/10/20 19:02:14 by evassili         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*get_env_var(char *var_name, t_shell *shell)
{
	int		i;
	size_t	len;

	len = ft_strlen(var_name);
	i = 0;
	while (shell->env[i])
	{
		if (ft_strncmp(shell->env[i], var_name, len) == 0)
		{
			if (shell->env[i][len] == '=')
				return (shell->env[i] + len + 1);
		}
		i++;
	}
	return (NULL);
}

char	*get_var_value(char *var_name, t_shell *shell)
{
	char	*value;

	if (ft_strncmp(var_name, "?", 2) == 0)
		return (ft_itoa(shell->exit_code));
	value = get_env_var(var_name, shell);
	if (!value)
		return (ft_strdup(""));
	return (ft_strdup(value));
}

int	get_var_name_len(char *str)
{
	int	len;

	len = 0;
	if (str[0] == '?')
		return (1);
	if (!ft_isalpha(str[0]) && str[0] != '_')
		return (0);
	while (str[len] && (ft_isalnum(str[len]) || str[len] == '_'))
		len++;
	return (len);
}

char	*build_expanded(char *s, char *val, int *i, int vlen)
{
	char	*result;
	char	*temp1;
	char	*temp2;
	char	*before;
	char	*after;

	before = ft_substr(s, 0, *i);
	after = ft_strdup(s + *i + vlen + 1);
	temp1 = ft_strjoin(before, val);
	temp2 = ft_strjoin(temp1, after);
	free(before);
	free(after);
	free(temp1);
	result = temp2;
	*i += ft_strlen(val);
	return (result);
}
