/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_medium_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcharbon <dcharbon@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 15:19:52 by dcharbon          #+#    #+#             */
/*   Updated: 2026/12/08 15:19:52 by dcharbon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/push_swap.h"

void	rotate_max(t_stack *b, t_stats *stats, int pos, int reverse)
{
	int	i;

	i = 0;
	if (reverse)
	{
		while (i < b->size - pos)
		{
			rrb(b, stats);
			i++;
		}
	}
	else
	{
		while (i < pos)
		{
			rb(b, stats);
			i++;
		}
	}
}

static int	medium_max_position(t_stack *b)
{
	t_node	*node;
	int		max;
	int		pos;
	int		max_pos;

	node = b->head;
	max = node->rank;
	pos = 0;
	max_pos = 0;
	while (node)
	{
		if (node->rank > max)
		{
			max = node->rank;
			max_pos = pos;
		}
		node = node->next;
		pos++;
	}
	return (max_pos);
}

static void	push_max_a(t_stack *a, t_stack *b, t_stats *stats)
{
	int	pos;

	if (!a || !b || !b->head || !stats)
		return ;
	pos = medium_max_position(b);
	rotate_max(b, stats, pos, pos > b->size / 2);
	pa(a, b, stats);
}

void	push_chunks_a(t_stack *a, t_stack *b, t_stats *stats)
{
	while (b->size > 0)
		push_max_a(a, b, stats);
}
