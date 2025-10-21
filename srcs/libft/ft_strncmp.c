/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strncmp.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evassili <evassili@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/13 15:03:00 by evassili          #+#    #+#             */
/*   Updated: 2025/10/12 16:07:46 by evassili         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_strncmp(const char *s1, const char *s2, size_t n)
{
	size_t		i;

	i = 0;
	if (i < n)
	{
		while (s1[i] == s2[i] && i < n - 1 && s1[i] && s2[i])
			i ++;
		if (s1[i] == 0 && s2[i])
			return (-1);
		if (s2[i] == 0 && s1[i])
			return (1);
		return ((unsigned char)s1[i] - (unsigned char)s2[i]);
	}
	else
		return (0);
}

// #include <string.h>
// #include <stdio.h>

// int main()
// {
// 	// char	*str1 = "bonjour";
// 	// char	*str2 = "bojour";

// 	// printf("strncmp = %d\n", strncmp(str1, str2, 3));
// 	// printf("ft_strncmp = %d\n", ft_strncmp(str1, str2, 3));

// 	printf("ft_strncmp = %d\n", ft_strncmp("test\200", "test\0", 6));
// 	printf("strncmp = %d\n", strncmp("test\200", "test\0", 6));
// 	return 0;
// }
