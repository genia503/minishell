/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parce_pipes.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evassili <evassili@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 16:41:23 by evassili          #+#    #+#             */
/*   Updated: 2025/10/14 16:52:36 by evassili         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	count_pipes(char *line)
{
	int		count;
	int		i;
	char	quote;

	count = 0;
	i = 0;
	quote = 0;
	while (line[i])
	{
		if ((line[i] == '\'' || line[i] == '"') && !quote)
			quote = line[i];
		else if (line[i] == quote)
			quote = 0;
		else if (line[i] == '|' && !quote)
			count++;
		i++;
	}
	return (count);
}

char	*extract_cmd_segment(char **line)
{
	char	*start;
	char	*segment;
	int		len;
	char	quote;

	while (**line == ' ' || **line == '\t')
		(*line)++;
	start = *line;
	len = 0;
	quote = 0;
	while ((*line)[len])
	{
		if (((*line)[len] == '\'' || (*line)[len] == '"') && !quote)
			quote = (*line)[len];
		else if ((*line)[len] == quote)
			quote = 0;
		else if ((*line)[len] == '|' && !quote)
			break ;
		len++;
	}
	segment = ft_substr(start, 0, len);
	*line += len;
	if (**line == '|')
		(*line)++;
	return (segment);
}

t_cmd	*create_cmd(char *segment, t_shell *shell)
{
	t_cmd	*cmd;
	t_token	*tokens;

	tokens = tokenize(segment, shell);
	if (!tokens)
		return (NULL);
	cmd = malloc(sizeof(t_cmd));
	if (!cmd)
		return (free_tokens(tokens), NULL);
	cmd->args = tokens->args;
	cmd->count = tokens->count;
	cmd->redirs = tokens->redirs;
	cmd->next = NULL;
	free(tokens);
	return (cmd);
}
