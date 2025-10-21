/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirections_heredoc.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evassili <evassili@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 22:24:07 by evassili          #+#    #+#             */
/*   Updated: 2025/10/21 19:14:42 by evassili         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	write_line(int fd, char *line, t_shell *shell)
{
	char	*expanded;

	expanded = expand_variables(line, shell);
	write(fd, expanded, ft_strlen(expanded));
	write(fd, "\n", 1);
	free(expanded);
}

static int	read_loop(int fd, char *delim, t_shell *shell)
{
	char	*line;
	size_t	len;

	len = ft_strlen(delim);
	while (1)
	{
		line = readline("> ");
		if (!line)
			return (printf("\n"), -1);
		if (ft_strncmp(line, delim, len) == 0 && line[len] == '\0')
			return (free(line), 0);
		write_line(fd, line, shell);
		free(line);
	}
}

char	*process_heredoc(char *delimiter, t_shell *shell)
{
	char	tmpfile[30];
	int		fd;

	ft_strlcpy(tmpfile, "/tmp/.heredoc_XXXXXX", 30);
	fd = mkstemp(tmpfile);
	if (fd < 0)
		return (perror("mkstemp"), NULL);
	setup_signals_heredoc();
	if (read_loop(fd, delimiter, shell) < 0)
		return (close(fd), unlink(tmpfile), NULL);
	close(fd);
	setup_signals_interactive();
	return (ft_strdup(tmpfile));
}

int	apply_redirections(t_redir *redirs, t_shell *shell)
{
	shell = shell;
	while (redirs)
	{
		if (redirs->type == REDIR_IN)
		{
			if (apply_redir_in(redirs->file) < 0)
				return (-1);
		}
		else if (redirs->type == REDIR_OUT)
		{
			if (apply_redir_out(redirs->file, 0) < 0)
				return (-1);
		}
		else if (redirs->type == REDIR_APPEND)
		{
			if (apply_redir_out(redirs->file, 1) < 0)
				return (-1);
		}
		redirs = redirs->next;
	}
	return (setup_signals_interactive(), 0);
}
