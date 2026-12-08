/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_simple.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcharbon <dcharbon@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 15:20:14 by dcharbon          #+#    #+#             */
/*   Updated: 2026/12/08 15:20:14 by dcharbon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/push_swap.h"

static int	simple_find_min_position(t_stack *a)
{
	t_node	*node;
	int		min;
	int		pos;
	int		i;

	if (!a || !a->head)
		return (-1);
	node = a->head;
	min = node->rank;
	pos = 0;
	i = 0;
	while (node)
	{
		if (node->rank < min)
		{
			min = node->rank;
			pos = i;
		}
		i++;
		node = node->next;
	}
	return (pos);
}

static void	move_min_top(t_stack *a, t_stats *stats, int pos)
{
	int	i;

	i = 0;
	if (pos <= a->size / 2)
	{
		while (i < pos)
		{
			ra(a, stats);
			i++;
		}
	}
	else
	{
		while (i < a->size - pos)
		{
			rra(a, stats);
			i++;
		}
	}
}

void	sort_simple(t_stack *a, t_stack *b, t_stats *stats)
{
	int	pos;

	if (!a || !b || !stats)
		return ;
	while (a->size > 0)
	{
		pos = simple_find_min_position(a);
		if (pos < 0)
			return ;
		move_min_top(a, stats, pos);
		pb(a, b, stats);
	}
	while (b->size > 0)
		pa(a, b, stats);
}
