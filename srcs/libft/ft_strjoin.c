/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evassili <evassili@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/19 18:30:09 by evassili          #+#    #+#             */
/*   Updated: 2025/10/12 15:26:13 by evassili         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*ft_strjoin(char const *s1, char const *s2)
{
	int		size;
	int		i;
	int		j;
	char	*join;

	size = ft_strlen(s1) + ft_strlen(s2);
	join = malloc((size + 1) * sizeof(char));
	if (join == 0)
		return (NULL);
	i = 0;
	while (s1[i])
	{
		join[i] = s1[i];
		i ++;
	}
	j = 0;
	while (s2[j])
	{
		join[i] = s2[j];
		i ++;
		j ++;
	}
	join[i] = 0;
	return (join);
}

// int main()
// {
// 	printf("%s\n", ft_strjoin("abcd", "efghi"));
// 	return (0);
// }
