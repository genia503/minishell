/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evassili <evassili@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/19 13:09:37 by evassili          #+#    #+#             */
/*   Updated: 2025/10/12 16:07:48 by evassili         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char	*copy;
	size_t	i;
	size_t	len_s;

	len_s = ft_strlen(s);
	if (start >= len_s)
		return (ft_calloc(1, 1));
	if (len > len_s - start)
		len = len_s - start;
	copy = malloc((len + 1) * sizeof(char));
	if (copy == 0)
		return (NULL);
	i = 0;
	while (i < len && s[start] && start <= len_s)
	{
		copy[i] = s[start];
		i ++;
		start ++;
	}
	copy[i] = 0;
	return (copy);
}

// #include <stdio.h>

// int	main()
// {
// 	char	*maLongueChaine = "tripouille";
// 	size_t	index = 100;
// 	size_t	len = 1;

// 	printf("%s\n", ft_substr(maLongueChaine, index, len));
// 	return (0);
// }
