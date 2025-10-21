/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer_quotes.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evassili <evassili@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/12 20:26:44 by evassili          #+#    #+#             */
/*   Updated: 2025/10/18 14:18:55 by evassili         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	is_redir_char(char c)
{
	return (c == '<' || c == '>');
}

static char	*extract_redir_only(char **str)
{
	char	*op;
	int		len;

	if ((*str)[0] == '>' && (*str)[1] == '>')
		len = 2;
	else if ((*str)[0] == '<' && (*str)[1] == '<')
		len = 2;
	else
		len = 1;
	op = ft_substr(*str, 0, len);
	*str += len;
	return (op);
}

static int	get_word_len(char *str)
{
	int		len;
	char	quote;

	len = 0;
	while (str[len] && str[len] != ' ' && str[len] != '\t'
		&& !is_redir_char(str[len]))
	{
		if (str[len] == '\'' || str[len] == '"')
		{
			quote = str[len++];
			while (str[len] && str[len] != quote)
				len++;
			if (str[len])
				len++;
		}
		else
			len++;
	}
	return (len);
}

static char	*remove_quotes(char *str)
{
	char	*result;
	int		i;
	int		j;
	char	quote;

	result = malloc(ft_strlen(str) + 1);
	if (!result)
		return (NULL);
	i = 0;
	j = 0;
	while (str[i])
	{
		if (str[i] == '\'' || str[i] == '"')
		{
			quote = str[i++];
			while (str[i] && str[i] != quote)
				result[j++] = str[i++];
			if (str[i])
				i++;
		}
		else
			result[j++] = str[i++];
	}
	result[j] = '\0';
	return (result);
}

char	*extract_word_quotes(char **str, t_shell *shell)
{
	char	*word;
	char	*temp;
	char	*expanded;
	int		len;

	while (**str == ' ' || **str == '\t')
		(*str)++;
	if (is_redir_char(**str))
		return (extract_redir_only(str));
	len = get_word_len(*str);
	temp = ft_substr(*str, 0, len);
	if (!temp)
		return (NULL);
	expanded = expand_variables(temp, shell);
	free(temp);
	if (!expanded)
		return (NULL);
	word = remove_quotes(expanded);
	free(expanded);
	*str += len;
	return (word);
}
