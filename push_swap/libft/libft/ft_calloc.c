/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcharbon <dcharbon@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 14:47:25 by dcharbon          #+#    #+#             */
/*   Updated: 2026/12/08 14:47:25 by dcharbon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft.h"

void	*ft_calloc(size_t num, size_t size)
{
	size_t			i;
	char			*result;

	i = 0;
	if (num != 0 && size > __SIZE_MAX__ / num)
		return (NULL);
	result = (char *)malloc(num * size);
	if (result == NULL)
		return (NULL);
	while (i < (num * size))
	{
		result[i] = 0;
		i++;
	}
	return (result);
}
