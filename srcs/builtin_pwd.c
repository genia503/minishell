/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_pwd.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evassili <evassili@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/12 19:29:42 by evassili          #+#    #+#             */
/*   Updated: 2025/10/12 19:29:44 by evassili         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	builtin_pwd(char **args)
{
	char	path[1024];

	(void)args;
	if (getcwd(path, 1024))
	{
		printf("%s\n", path);
		return (0);
	}
	perror("pwd");
	return (1);
}
