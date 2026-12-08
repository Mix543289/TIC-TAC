/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcpy.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcharbon <dcharbon@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 15:14:00 by dcharbon          #+#    #+#             */
/*   Updated: 2026/12/08 15:14:00 by dcharbon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft.h"

void	*ft_memcpy(void *dest, const void *src, size_t n)
{
	size_t			i;
	unsigned char	*jsrc;
	unsigned char	*kdest;

	i = 0;
	jsrc = (unsigned char *)src;
	kdest = (unsigned char *)dest;
	while (i < n)
	{
		kdest[i] = jsrc[i];
		i++;
	}
	return (kdest);
}
