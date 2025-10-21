/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evassili <evassili@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/14 12:26:34 by evassili          #+#    #+#             */
/*   Updated: 2025/10/12 15:24:35 by evassili         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	*ft_calloc(size_t nmemb, size_t size)
{
	void	*tab;
	size_t	i;

	tab = malloc (nmemb * size);
	if (tab == 0)
		return (0);
	i = 0;
	while (i < nmemb * size)
	{
		((char *)tab)[i] = 0;
		i ++;
	}
	return (tab);
}

// #include <stdio.h>
// #include <assert.h>

// #define INT_NUMBER 10

// int main() {

//     int i;
//     int * pointer = (int *) ft_calloc( INT_NUMBER, sizeof(int) );

//     /* Un petit test sur le bon fonctionnement de calloc */
//     assert( pointer != NULL );

// 	for (i=0; i<INT_NUMBER; i++ ) {
//         printf( "%d ", pointer[i] );
//     }
// 	printf( "\n" );
//     /* Le dernier élément du tableau ne sera pas affecté par la */
//     /* boucle mais n'oubliez pas que calloc initialise de toute */
//     /* façon à 0 chaque octet. */
//     for ( i=0; i<INT_NUMBER-1; i++ ) {
//         pointer[i] = i;
//     }
//     /* On affiche le contenu du tableau d'entier */
//     /* Ce qui donne : 0 1 2 3 4 5 6 7 8 0 */
//     for (i=0; i<INT_NUMBER; i++ ) {
//         printf( "%d ", pointer[i] );
//     }
//     printf( "\n" );

//     /* On libère le bloc de mémoire alloué dynamiquement */
//     free( pointer );

//     return 0;
// }
