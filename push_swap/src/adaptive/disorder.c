/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   disorder.c                                        :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: username <username@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/04 14:29:11 by username         #+#    #+#              */
/*   Updated: 2026/12/04 14:29:11 by username        ###   ########.fr        */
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
