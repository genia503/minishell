/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evassili <evassili@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/12 16:25:32 by evassili          #+#    #+#             */
/*   Updated: 2025/10/18 15:07:29 by evassili         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	free_tokens(t_token *tokens)
{
	int	i;

	if (!tokens)
		return ;
	if (tokens->args)
	{
		i = 0;
		while (i < tokens->count)
		{
			free(tokens->args[i]);
			i++;
		}
		free(tokens->args);
	}
	free_redirs(tokens->redirs);
	free(tokens);
}

static int	handle_quote_count(char **str, int *in_word)
{
	char	quote;

	*in_word = 1;
	quote = **str;
	(*str)++;
	while (**str && **str != quote)
		(*str)++;
	if (**str)
		(*str)++;
	*in_word = 0;
	return (1);
}

static int	count_tokens_quotes(char *str)
{
	int		count;
	int		in_word;

	count = 0;
	in_word = 0;
	while (*str)
	{
		if ((*str == '\'' || *str == '"') && !in_word)
		{
			count += handle_quote_count(&str, &in_word);
			continue ;
		}
		if (*str != ' ' && *str != '\t' && !in_word)
		{
			in_word = 1;
			count++;
			if (*str == '<' || *str == '>')
				in_word = 0;
		}
		else if ((*str == ' ' || *str == '\t') && in_word)
			in_word = 0;
		str++;
	}
	return (count);
}

static void	fill_args(t_token *tokens, char **line, t_shell *shell)
{
	int		i;
	int		j;
	char	*word;

	i = 0;
	j = 0;
	while (i < tokens->count)
	{
		word = extract_word_quotes(line, shell);
		if (word && word[0])
			tokens->args[j++] = word;
		else
		{
			if (word)
				free(word);
		}
		i++;
	}
	tokens->args[j] = NULL;
	tokens->count = j;
}

t_token	*tokenize(char *line, t_shell *shell)
{
	t_token	*tokens;

	tokens = malloc(sizeof(t_token));
	if (!tokens)
		return (NULL);
	tokens->count = count_tokens_quotes(line);
	if (tokens->count == 0)
		return (tokens->args = NULL, tokens->redirs = NULL, tokens);
	tokens->args = malloc(sizeof(char *) * (tokens->count + 1));
	if (!tokens->args)
		return (free(tokens), NULL);
	fill_args(tokens, &line, shell);
	tokens->redirs = NULL;
	extract_redirs(tokens);
	return (tokens);
}
