/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_vars_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evassili <evassili@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/12 20:43:24 by evassili          #+#    #+#             */
/*   Updated: 2025/10/21 20:11:22 by evassili         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	update_quote(char c, char *quote)
{
	if ((c == '\'' || c == '"') && !(*quote))
		*quote = c;
	else if (c == *quote)
		*quote = 0;
}

static int	should_expand(char *str, int i, char quote)
{
	if (str[i] != '$')
		return (0);
	if (quote == '\'')
		return (0);
	if (!str[i + 1])
		return (0);
	return (1);
}

static char	*do_expand(char *res, int *i, t_shell *shell)
{
	char	*var_name;
	char	*var_value;
	char	*new_res;
	int		var_len;

	var_len = get_var_name_len(res + *i + 1);
	if (var_len == 0)
		return ((*i)++, res);
	var_name = ft_substr(res + *i + 1, 0, var_len);
	if (!var_name)
		return (free(res), NULL);
	var_value = get_var_value(var_name, shell);
	free(var_name);
	if (!var_value)
		return (free(res), NULL);
	new_res = build_expanded(res, var_value, i, var_len);
	free(var_value);
	free(res);
	if (!new_res)
		return (NULL);
	return (new_res);
}

char	*expand_variables(char *str, t_shell *shell)
{
	char	*result;
	char	quote;
	int		i;

	result = ft_strdup(str);
	if (!result)
		return (NULL);
	i = 0;
	quote = 0;
	while (result[i])
	{
		update_quote(result[i], &quote);
		if (should_expand(result, i, quote))
		{
			result = do_expand(result, &i, shell);
			if (!result)
				return (NULL);
			continue ;
		}
		i++;
	}
	return (result);
}
