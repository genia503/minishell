/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evassili <evassili@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/12 18:55:17 by evassili          #+#    #+#             */
/*   Updated: 2025/10/12 15:26:13 by evassili         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

size_t	ft_strlcat(char *dst, const char *src, size_t size)
{
	size_t	i;
	size_t	lend;

	i = 0;
	lend = ft_strlen(dst);
	if (size == 0)
		return (ft_strlen(src));
	if (size <= lend)
		return (size + ft_strlen(src));
	while (src[i] && size - 1 > (lend + i))
	{
		dst[lend + i] = src[i];
		i ++;
	}
	if ((lend + i) < size)
		dst[lend + i] = '\0';
	return (lend + ft_strlen(src));
}
