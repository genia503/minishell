/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strdup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evassili <evassili@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/14 11:15:27 by evassili          #+#    #+#             */
/*   Updated: 2025/10/12 15:26:14 by evassili         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*ft_strdup(const char *s)
{
	char	*str_copy;
	size_t	i;

	i = ft_strlen(s);
	str_copy = malloc((i + 1) * sizeof(char));
	if (!str_copy)
		return (NULL);
	str_copy[i] = 0;
	while (i > 0)
	{
		i --;
		str_copy[i] = s[i];
	}
	return (str_copy);
}

// #include <ctype.h>
// #include <stdio.h>

// int main()
// {
//     const char * original = "The original string.";

//     // On duplique la chaîne de caractères initiale.
//     char *copy = ft_strdup(original);

//     // On affiche la chaîne finale
//     printf( "%s\n", copy );

//     // Sans oublier de libérer l'espace mémoire au final.
//     free( copy );

//     return EXIT_SUCCESS;
// }
