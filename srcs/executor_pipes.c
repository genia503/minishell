/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor_pipes.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evassili <evassili@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 16:42:23 by evassili          #+#    #+#             */
/*   Updated: 2025/10/21 20:21:31 by evassili         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	setup_pipe_fds(t_pipe_data *data)
{
	if (data->prev_fd != -1)
	{
		dup2(data->prev_fd, STDIN_FILENO);
		close(data->prev_fd);
	}
	if (!data->is_last)
	{
		dup2(data->pipefd[1], STDOUT_FILENO);
		close(data->pipefd[1]);
	}
	if (data->pipefd[0] != -1)
		close(data->pipefd[0]);
}

static void	exec_cmd_in_pipe(t_pipe_data *data)
{
	char	*cmd_path;

	setup_signals_exec();
	setup_pipe_fds(data);
	if (apply_redirections(data->cmd->redirs, data->shell) < 0)
		exit(1);
	if (is_builtin(data->cmd->args))
		exit(execute_builtin(data->cmd->args, data->shell));
	cmd_path = find_command(data->cmd->args[0], data->shell);
	if (!cmd_path)
		exit(handle_cmd_not_found(data->cmd->args[0]));
	if (execve(cmd_path, data->cmd->args, data->shell->env) == -1)
	{
		free(cmd_path);
		perror(data->cmd->args[0]);
		exit(127);
	}
}

int	handle_cmd_not_found(char *cmd)
{
	struct stat	st;

	if (!ft_strchr(cmd, '/'))
	{
		print_error("minishell: ", cmd, ": command not found\n");
		return (127);
	}
	if (stat(cmd, &st) == 0 && S_ISDIR(st.st_mode))
	{
		print_error(cmd, ": ", "Is a directory\n");
		return (126);
	}
	if (access(cmd, F_OK) == 0)
	{
		print_error(cmd, ": ", "Permission denied\n");
		return (126);
	}
	print_error("minishell: ", cmd, ": command not found\n");
	return (127);
}

pid_t	fork_and_exec(t_pipe_data *data)
{
	pid_t	pid;

	pid = fork();
	if (pid < 0)
		return (perror("fork"), -1);
	if (pid == 0)
		exec_cmd_in_pipe(data);
	return (pid);
}
