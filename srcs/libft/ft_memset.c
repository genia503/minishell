/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memset.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evassili <evassili@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/11 14:10:00 by evassili          #+#    #+#             */
/*   Updated: 2025/10/12 15:24:15 by evassili         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	*ft_memset(void *s, int c, size_t n)
{
	char	*start;

	start = s;
	while (n > 0)
	{
		*start = c;
		n --;
		start ++;
	}
	return (s);
}

// #include <stdio.h>
// int main()
// {
// 	char	chaine[30] = "ma chaine de characteres";
// 	int array [] = { 54, 85, 20, 63, 21 };
// 	unsigned int size = sizeof( int ) * 5;
//     int i = 0;
// 	while (i < 5)
// 	{
//         printf( "%d ", array[i]);
// 		i ++;
// 	}
// 	printf( "\n" );
// 	ft_memset( array, 0, size );
// 	i = 0;
// 	while (i < 5)
// 	{
//         printf( "%d ", array[i]);
// 		i ++;
// 	}
// 	printf( "\n" );
// 	printf("%s\n", chaine);
// 	ft_memset(chaine, 'a', 6);
// 	printf("%s\n", chaine);
// 	return 0;
// }
