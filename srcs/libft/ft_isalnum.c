/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isalnum.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evassili <evassili@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/11 11:59:46 by evassili          #+#    #+#             */
/*   Updated: 2025/10/12 15:57:18 by evassili         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_isalnum(int c)
{
	if ((c <= 90 && c >= 65) || (c <= 122 && c >= 97) || (c <= 57 && c >= 48))
		return (1);
	else
		return (0);
}

// int	main()
// {
// 	char *str = "123,./!@#$^&*(abcdefnopqwxyzABCDEFGHTXYZ";
// 	while (*str)
// 	{
// 		printf("%d", ft_isalnum(*str));
// 		str ++;
// 	}
// }
