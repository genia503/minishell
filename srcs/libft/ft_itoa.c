/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evassili <evassili@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/21 11:29:03 by evassili          #+#    #+#             */
/*   Updated: 2025/10/12 16:07:29 by evassili         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	ft_nbrlen(int n)
{
	int	len;

	len = 0;
	if (n < 0)
	{
		len ++;
		n = -n;
	}
	while (n > 0)
	{
		n = n / 10;
		len ++;
	}
	return (len);
}

char	*ft_itoa(int n)
{
	char	*nbr;
	int		len;

	if (n == INT_MIN)
		return (ft_strdup("-2147483648"));
	if (n == 0)
		return (ft_strdup("0"));
	len = ft_nbrlen(n);
	nbr = malloc ((len + 1) * sizeof(char));
	if (nbr == 0)
		return (NULL);
	if (n < 0)
	{
		nbr[0] = '-';
		n = -n;
	}
	nbr[len] = 0;
	while (n > 0)
	{
		nbr[len - 1] = (n % 10) + 48;
		len --;
		n = n / 10;
	}
	return (nbr);
}

// #include <stdio.h>
// int main()
// {
// 	int		n = -5859;

// 	char	*str = ft_itoa(n);
// 	printf("%s\n", str);
// 	free (str);
// }
