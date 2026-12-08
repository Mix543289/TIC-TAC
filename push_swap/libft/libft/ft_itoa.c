/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcharbon <dcharbon@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 14:48:40 by dcharbon          #+#    #+#             */
/*   Updated: 2026/12/08 14:48:40 by dcharbon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft.h"

static char	*ft_putnbr_to_str(long n, char *temp, int *i)
{
	if (n < 0)
	{
		temp[*i] = ('-');
		(*i)++;
		n = -n;
	}
	if (n >= 10)
	{
		ft_putnbr_to_str(n / 10, temp, i);
	}
	temp[*i] = n % 10 + '0';
	(*i)++;
	return (temp);
}

char	*ft_itoa(int n)
{
	char	*result;
	char	temp[12];
	char	*swap;
	int		len;
	int		i;

	i = 0;
	swap = ft_putnbr_to_str(n, temp, &i);
	swap[i] = '\0';
	len = (ft_strlen(swap)) + 1;
	result = malloc(len * sizeof(char));
	if (result == NULL)
		return (NULL);
	ft_strlcpy(result, swap, len);
	return (result);
}
