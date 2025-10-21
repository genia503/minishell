/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evassili <evassili@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/20 13:35:16 by evassili          #+#    #+#             */
/*   Updated: 2025/10/12 15:26:15 by evassili         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	**free_alloc(char **tab, int i)
{
	while (i >= 0)
	{
		free(tab[i]);
		i--;
	}
	free(tab);
	return (NULL);
}

static void	initialize_vars(int *i, int *j, int *len, int val_len)
{
	*i = 0;
	*j = 0;
	*len = val_len;
}

static int	nb_of_strs(const char *str, char c)
{
	int	count;
	int	i;

	if (c == 0)
		return (1);
	count = 0;
	i = 0;
	while (str[i])
	{
		if (str[i] != c)
		{
			while ((str[i] != c) && str[i])
				i ++;
			count ++;
		}
		while (str[i] == c)
			i ++;
	}
	return (count);
}

static int	len_word(const char *str, char c)
{
	int	len;

	len = 0;
	if (c == 0)
		return (ft_strlen(str));
	while (str[len] && (str[len] != c))
		len ++;
	return (len);
}

char	**ft_split(char const *s, char c)
{
	char	**final_tab;
	int		i;
	int		j;
	int		len;

	initialize_vars(&i, &j, &len, nb_of_strs(s, c));
	final_tab = ft_calloc((len + 1), sizeof(char *));
	if (final_tab == 0)
		return (NULL);
	final_tab[len] = 0;
	while (s[j])
	{
		if (s[j] != c)
		{
			final_tab[i] = ft_substr(s, j, len_word(&s[j], c));
			if (final_tab[i] == 0)
				return (free_alloc(final_tab, i));
			j = j + len_word(&s[j], c);
			i ++;
		}
		while (s[j] == c && s[j])
			j ++;
	}
	return (final_tab);
}

// int main()
// {
// 	char	*str = "What color is your Bugatti?";
// 	char	c = '\0';
// 	char	**strr = ft_split(str, c);
// 	int		i = 0;

// 	while (strr[i])
// 	{
// 		printf("%s\n", strr[i]);
// 		i ++;
// 	}
// 	// Free allocated memory
//     i = 0;
//     while (strr[i])  // Free all words in the array
//     {
//         free(strr[i]);
//         i++;
//     }
//     free(strr);  // Finally, free the array itself
// 	return (0);
// }
