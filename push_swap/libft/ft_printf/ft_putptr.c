/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putptr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcharbon <dcharbon@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 14:44:26 by dcharbon          #+#    #+#             */
/*   Updated: 2026/12/08 14:44:26 by dcharbon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft.h"

int	ft_putptr(void *ptr)
{
	int	count;

	count = 0;
	if (ptr == NULL)
		count = count + ft_putstr("(nil)");
	else
	{
		count = count + ft_putstr("0x");
		count = count + ft_puthex((unsigned long)ptr, 'x');
	}
	return (count);
}
