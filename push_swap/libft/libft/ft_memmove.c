/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memmove.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcharbon <dcharbon@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 15:14:07 by dcharbon          #+#    #+#             */
/*   Updated: 2026/12/08 15:14:07 by dcharbon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft.h"

void	*ft_memmove(void *dest, const void *src, size_t n)
{
	size_t			i;
	unsigned char	*jsrc;
	unsigned char	*kdest;

	jsrc = (unsigned char *)src;
	kdest = (unsigned char *)dest;
	if (jsrc == kdest || n == 0)
		return (kdest);
	if (kdest < jsrc)
	{
		i = 0;
		while (i < n)
		{
			kdest[i] = jsrc[i];
			i++;
		}
	}
	else if (jsrc < kdest)
	{
		while (n--)
		{
			kdest[n] = jsrc[n];
		}
	}
	return (kdest);
}
