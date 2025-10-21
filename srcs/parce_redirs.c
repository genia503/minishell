/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parce_redirs.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evassili <evassili@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 22:20:25 by evassili          #+#    #+#             */
/*   Updated: 2025/10/18 14:33:57 by evassili         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	is_redir_token(char *token)
{
	if (!token)
		return (0);
	if (ft_strncmp(token, ">>", 3) == 0)
		return (1);
	if (ft_strncmp(token, "<<", 3) == 0)
		return (1);
	if (ft_strncmp(token, ">", 2) == 0)
		return (1);
	if (ft_strncmp(token, "<", 2) == 0)
		return (1);
	return (0);
}

static t_redir_type	get_type(char *token)
{
	if (ft_strncmp(token, ">>", 2) == 0)
		return (REDIR_APPEND);
	if (ft_strncmp(token, "<<", 2) == 0)
		return (REDIR_HEREDOC);
	if (token[0] == '>')
		return (REDIR_OUT);
	return (REDIR_IN);
}

void	extract_redirs(t_token *tokens)
{
	int		i;
	int		j;
	t_redir	*redir;

	tokens->redirs = NULL;
	i = 0;
	j = 0;
	while (i < tokens->count)
	{
		if (is_redir_token(tokens->args[i]) && tokens->args[i + 1])
		{
			redir = create_redir(get_type(tokens->args[i]),
					tokens->args[i + 1]);
			add_redir(&tokens->redirs, redir);
			free(tokens->args[i]);
			free(tokens->args[i + 1]);
			i += 2;
		}
		else
			tokens->args[j++] = tokens->args[i++];
	}
	tokens->args[j] = NULL;
	tokens->count = j;
}
