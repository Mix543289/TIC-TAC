/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_medium.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcharbon <dcharbon@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 15:19:59 by dcharbon          #+#    #+#             */
/*   Updated: 2026/12/08 15:19:59 by dcharbon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/push_swap.h"

static int	get_chunk_size(int size)
{
	int	chunk;

	chunk = 1;
	while ((long)chunk * chunk < size)
		chunk++;
	return (2 * chunk);
}

static void	push_chunk_b(t_stack *a, t_stack *b, t_stats *stats,
		t_chunk *chunk)
{
	int	left;
	int	check;

	if (!a || !a->head || !stats || !b || !chunk)
		return ;
	left = chunk->end - chunk->start;
	check = a->size;
	while (left > 0 && check > 0 && a->head)
	{
		if (a->head->rank >= chunk->start
			&& a->head->rank < chunk->end)
		{
			pb(a, b, stats);
			if (b->head->rank < (chunk->start + chunk->end) / 2)
				rb(b, stats);
			left--;
		}
		else
			ra(a, stats);
		check--;
	}
}

void	sort_medium(t_stack *a, t_stack *b, t_stats *stats)
{
	int		size;
	int		chunk;
	t_chunk	range;

	if (!a || !b || !stats || !a->head)
		return ;
	size = a->size;
	chunk = get_chunk_size(size);
	range.start = 0;
	while (range.start < size)
	{
		range.end = range.start + chunk;
		if (range.end > size)
			range.end = size;
		push_chunk_b(a, b, stats, &range);
		range.start += chunk;
	}
	if (b->size != size)
		return ;
	push_chunks_a(a, b, stats);
}
