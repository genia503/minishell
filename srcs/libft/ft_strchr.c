/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evassili <evassili@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/13 14:18:25 by evassili          #+#    #+#             */
/*   Updated: 2025/10/12 15:25:42 by evassili         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*ft_strchr(const char *s, int c)
{
	char	cc;

	cc = c;
	while (*s)
	{
		if (*s == cc)
			return ((char *)s);
		s ++;
	}
	if (*s == cc)
		return ((char *)s);
	return (0);
}

// #include <stdio.h>
// #include <string.h>

// int main()
// {
// 	char *str = "Babcdefghijklmnopqrstonjour";
// 	printf("strchr : %s\n", strchr(str, '\0'));
// 	printf("ft_strchr : %s\n", ft_strchr(str, '\0'));
// 	printf("strchr : %s\n", strchr(str, 'a' + 256));
// 	printf("ft_strchr : %s", ft_strchr(str, 'a' + 256));
// 	return (0);
// }
