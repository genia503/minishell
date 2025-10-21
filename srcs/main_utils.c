/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evassili <evassili@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 16:43:25 by evassili          #+#    #+#             */
/*   Updated: 2025/10/21 20:20:59 by evassili         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	cleanup_heredoc_files(t_pipeline *pipeline)
{
	t_cmd	*cmd;
	t_redir	*redir;

	cmd = pipeline->cmds;
	while (cmd)
	{
		redir = cmd->redirs;
		while (redir)
		{
			if (redir->type == REDIR_IN && ft_strncmp(redir->file,
					"/tmp/.heredoc_", 14) == 0)
				unlink(redir->file);
			redir = redir->next;
		}
		cmd = cmd->next;
	}
	return (0);
}

int	save_fds(int saved[2])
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

static void	exec_single_builtin(t_pipeline *pipeline, t_shell *shell)
{
	int	saved_fds[2];

	if (save_fds(saved_fds) < 0)
	{
		shell->exit_code = 1;
		return ;
	}
	if (apply_redirections(pipeline->cmds->redirs, shell) >= 0)
		shell->exit_code = execute_builtin(pipeline->cmds->args, shell);
	else
		shell->exit_code = 1;
	restore_fds(saved_fds);
}

static int	preprocess_heredocs(t_pipeline *pipeline, t_shell *shell)
{
	t_cmd	*cmd;
	t_redir	*redir;
	char	*tmpfile;

	cmd = pipeline->cmds;
	while (cmd)
	{
		redir = cmd->redirs;
		while (redir)
		{
			if (redir->type == REDIR_HEREDOC)
			{
				tmpfile = process_heredoc(redir->file, shell);
				if (!tmpfile)
					return (-1);
				free(redir->file);
				redir->file = tmpfile;
				redir->type = REDIR_IN;
			}
			redir = redir->next;
		}
		cmd = cmd->next;
	}
	return (0);
}

void	execute_line(t_pipeline *pipeline, t_shell *shell)
{
	if (!pipeline || !pipeline->cmds)
		return ;
	if (preprocess_heredocs(pipeline, shell) < 0)
	{
		shell->exit_code = 1;
		return ;
	}
	if (pipeline->cmd_count == 1 && pipeline->cmds->count > 0)
	{
		if (is_builtin(pipeline->cmds->args))
			exec_single_builtin(pipeline, shell);
		else
			shell->exit_code = execute_pipeline(pipeline, shell);
	}
	else if (pipeline->cmd_count > 1)
		shell->exit_code = execute_pipeline(pipeline, shell);
}
