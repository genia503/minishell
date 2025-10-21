/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor_external.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evassili <evassili@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/12 20:13:10 by evassili          #+#    #+#             */
/*   Updated: 2025/10/18 15:29:23 by evassili         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*get_path_env(t_shell *shell)
{
	int	i;

	i = 0;
	while (shell->env[i])
	{
		if (ft_strncmp(shell->env[i], "PATH=", 5) == 0)
			return (shell->env[i] + 5);
		i++;
	}
	return (NULL);
}

static void	free_paths(char **paths)
{
	int	i;

	i = 0;
	while (paths[i])
		free(paths[i++]);
	free(paths);
}

static char	*build_and_check(char *dir, char *cmd, char **paths)
{
	char	*temp;
	char	*full_path;

	temp = ft_strjoin(dir, "/");
	if (!temp)
		return (NULL);
	full_path = ft_strjoin(temp, cmd);
	free(temp);
	if (!full_path)
		return (NULL);
	if (access(full_path, X_OK) == 0)
		return (free_paths(paths), full_path);
	free(full_path);
	return (NULL);
}

static char	*find_in_path(char *cmd, char *path_env)
{
	char	**paths;
	char	*result;
	int		i;

	paths = ft_split(path_env, ':');
	if (!paths)
		return (NULL);
	i = 0;
	while (paths[i])
	{
		result = build_and_check(paths[i], cmd, paths);
		if (result)
			return (result);
		i++;
	}
	free_paths(paths);
	return (NULL);
}

char	*find_command(char *cmd, t_shell *shell)
{
	char		*path_env;
	struct stat	st;

	if (!cmd || !cmd[0])
		return (NULL);
	if (ft_strchr(cmd, '/'))
	{
		if (stat(cmd, &st) == 0 && S_ISDIR(st.st_mode))
			return (NULL);
		if (access(cmd, F_OK) != 0 || access(cmd, X_OK) != 0)
			return (NULL);
		return (ft_strdup(cmd));
	}
	path_env = get_path_env(shell);
	if (!path_env)
		return (NULL);
	return (find_in_path(cmd, path_env));
}
