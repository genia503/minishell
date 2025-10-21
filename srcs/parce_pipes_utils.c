/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parce_pipes_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evassili <evassili@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 16:41:41 by evassili          #+#    #+#             */
/*   Updated: 2025/10/21 19:38:55 by evassili         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	add_cmd_to_pipeline(t_cmd **head, t_cmd *new_cmd)
{
	t_cmd	*current;

	if (!*head)
	{
		*head = new_cmd;
		return ;
	}
	current = *head;
	while (current->next)
		current = current->next;
	current->next = new_cmd;
}

static int	process_segment(char *segment, t_shell *shell, t_pipeline *pipeline)
{
	t_cmd	*cmd;

	cmd = create_cmd(segment, shell);
	free(segment);
	if (!cmd)
	{
		free_pipeline(pipeline);
		return (0);
	}
	add_cmd_to_pipeline(&pipeline->cmds, cmd);
	return (1);
}

t_pipeline	*parse_pipeline(char *line, t_shell *shell)
{
	t_pipeline	*pipeline;
	char		*segment;

	pipeline = malloc(sizeof(t_pipeline));
	if (!pipeline)
		return (NULL);
	pipeline->cmds = NULL;
	pipeline->cmd_count = count_pipes(line) + 1;
	while (*line)
	{
		segment = extract_cmd_segment(&line);
		if (!segment || !*segment)
		{
			free(segment);
			continue ;
		}
		if (!process_segment(segment, shell, pipeline))
			return (NULL);
	}
	return (pipeline);
}

void	free_pipeline(t_pipeline *pipeline)
{
	t_cmd	*current;
	t_cmd	*next;
	int		i;

	if (!pipeline)
		return ;
	current = pipeline->cmds;
	while (current)
	{
		next = current->next;
		i = 0;
		if (current->args)
		{
			while (current->args[i])
				free(current->args[i++]);
			free(current->args);
		}
		free_redirs(current->redirs);
		free(current);
		current = next;
	}
	free(pipeline);
}
