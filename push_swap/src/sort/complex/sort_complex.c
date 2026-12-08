/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_complex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcharbon <dcharbon@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 15:19:45 by dcharbon          #+#    #+#             */
/*   Updated: 2026/12/08 15:19:45 by dcharbon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/push_swap.h"

static void	move_a_to_b(t_stack *a, t_stack *b, t_stats *stats)
{
	t_move	move;

	while (a->size > 3)
	{
		move = find_best_move(a, b);
		execute_move(a, b, stats, move);
	}
}

static void	move_b_to_a(t_stack *a, t_stack *b, t_stats *stats)
{
	t_move	move;

	while (b->size > 0)
	{
		if (!get_back_cost(a, b, &move))
			return ;
		execute_move_back(a, b, stats, move);
	}
}

void	sort_complex(t_stack *a, t_stack *b, t_stats *stats)
{
	if (!a || a->size <= 1 || !b || !stats)
		return ;
	if (a->size == 2)
	{
		sort_two(a, stats);
		return ;
	}
	if (a->size == 3)
	{
		sort_three(a, stats);
		return ;
	}
	init_stack_b(a, b, stats);
	move_a_to_b(a, b, stats);
	sort_three(a, stats);
	move_b_to_a(a, b, stats);
	rotate_min_to_top(a, stats);
}
