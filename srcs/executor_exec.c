/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor_exec.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evassili <evassili@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/12 20:18:26 by evassili          #+#    #+#             */
/*   Updated: 2025/10/21 18:47:06 by evassili         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	exec_child(t_exec_data *data)
{
	setup_signals_exec();
	if (apply_redirections(data->redirs, data->shell) < 0)
		exit(1);
	if (execve(data->cmd_path, data->args, data->shell->env) == -1)
	{
		if (errno == EACCES)
		{
			print_error("minishell: ", data->args[0], ": Permission denied\n");
			exit(126);
		}
		print_error("minishell: ", data->args[0], ": command not found\n");
		exit(127);
	}
}

static int	handle_exit_status(int status)
{
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	if (WIFSIGNALED(status))
	{
		if (WTERMSIG(status) == SIGQUIT)
			printf("Quit (core dumped)\n");
		return (128 + WTERMSIG(status));
	}
	return (1);
}

static int	fork_and_wait(t_exec_data *data)
{
	pid_t	pid;
	int		status;

	pid = fork();
	if (pid == -1)
		return (perror("fork"), free(data->cmd_path), 1);
	if (pid == 0)
		exec_child(data);
	free(data->cmd_path);
	setup_signals_wait();
	if (waitpid(pid, &status, 0) == -1)
		return (perror("waitpid"), 1);
	setup_signals_interactive();
	if (WIFSIGNALED(status) && WTERMSIG(status) == SIGINT)
		printf("\n");
	return (handle_exit_status(status));
}

int	execute_external(char **args, t_shell *shell, t_redir *redirs)
{
	t_exec_data	data;
	struct stat	st;

	data.args = args;
	data.shell = shell;
	data.redirs = redirs;
	data.cmd_path = find_command(args[0], shell);
	if (!data.cmd_path)
	{
		if (ft_strchr(args[0], '/') && stat(args[0], &st) == 0
			&& S_ISDIR(st.st_mode))
			return (print_error(args[0], ": ", "Is a directory\n"), 126);
		if (ft_strchr(args[0], '/') && access(args[0], F_OK) == 0)
			return (print_error(args[0], ": ", "Permission denied\n"), 126);
		return (print_error("minishell: ", args[0], ": command not found\n"),
			127);
	}
	return (fork_and_wait(&data));
}
