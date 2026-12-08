/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcharbon <dcharbon@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 15:15:19 by dcharbon          #+#    #+#             */
/*   Updated: 2026/12/08 15:15:19 by dcharbon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

double	compute_disorder(const t_stack *a)
{
	const t_node	*first;
	const t_node	*second;
	long long		inversions;
	long long		pairs;

	if (!a || a->size < 2)
		return (0.0);
	inversions = 0;
	pairs = (long long) a->size * (a->size - 1) / 2;
	first = a->head;
	while (first)
	{
		second = first->next;
		while (second)
		{
			if (first->value > second->value)
				inversions++;
			second = second->next;
		}
		first = first->next;
	}
	return ((double) inversions / (double) pairs);
}
