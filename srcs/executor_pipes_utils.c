/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor_pipes_utils.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evassili <evassili@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 16:42:36 by evassili          #+#    #+#             */
/*   Updated: 2025/10/20 18:18:11 by evassili         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	close_pipe_fds(int prev_fd, int pipefd[2], int has_next)
{
	if (prev_fd != -1)
		close(prev_fd);
	if (has_next)
		close(pipefd[1]);
}

static void	init_pipe_data(t_pipe_data *data, t_cmd *cmd, t_shell *shell)
{
	data->cmd = cmd;
	data->shell = shell;
	data->is_last = (cmd->next == NULL);
	data->pipefd[0] = -1;
	data->pipefd[1] = -1;
}

static int	fork_all_cmds(t_pipeline *pipeline, t_shell *shell, pid_t *pids)
{
	t_cmd		*current;
	t_pipe_data	data;
	int			i;

	current = pipeline->cmds;
	data.prev_fd = -1;
	i = 0;
	while (current)
	{
		init_pipe_data(&data, current, shell);
		if (current->next && pipe(data.pipefd) < 0)
			return (perror("pipe"), -1);
		pids[i] = fork_and_exec(&data);
		if (pids[i] < 0)
		{
			close_pipe_fds(data.prev_fd, data.pipefd, current->next != NULL);
			return (-1);
		}
		close_pipe_fds(data.prev_fd, data.pipefd, current->next != NULL);
		if (current->next)
			data.prev_fd = data.pipefd[0];
		current = current->next;
		i++;
	}
	return (0);
}

static int	wait_for_processes(pid_t *pids, int cmd_count)
{
	int	status;
	int	i;

	setup_signals_wait();
	i = 0;
	while (i < cmd_count)
	{
		waitpid(pids[i], &status, 0);
		i++;
	}
	free(pids);
	setup_signals_interactive();
	if (WIFSIGNALED(status) && WTERMSIG(status) == SIGINT)
		printf("\n");
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	if (WIFSIGNALED(status))
		return (128 + WTERMSIG(status));
	return (1);
}

int	execute_pipeline(t_pipeline *pipeline, t_shell *shell)
{
	pid_t	*pids;

	pids = malloc(sizeof(pid_t) * pipeline->cmd_count);
	if (!pids)
		return (1);
	if (fork_all_cmds(pipeline, shell, pids) < 0)
	{
		free(pids);
		return (1);
	}
	return (wait_for_processes(pids, pipeline->cmd_count));
}
