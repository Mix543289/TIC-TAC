/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   sort_complex_rotate.c                             :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: username <username@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/01 02:37:01 by username         #+#    #+#              */
/*   Updated: 2026/12/01 02:37:06 by username        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/push_swap.h"

void	rotate_both_up(t_stack *a, t_stack *b, t_stats *stats, t_move *move)
{
	int	*cost_a;
	int	*cost_b;

	if (!a || !a->head || !b || !b->head || !stats || !move)
		return ;
	cost_a = &move->cost_a;
	cost_b = &move->cost_b;
	while (*cost_a > 0 && *cost_b > 0)
	{
		rr(a, b, stats);
		(*cost_a)--;
		(*cost_b)--;
	}
}

void	rotate_both_down(t_stack *a, t_stack *b, t_stats *stats, t_move *move)
{
	int	*cost_a;
	int	*cost_b;

	if (!a || !a->head || !b || !b->head || !stats || !move)
		return ;
	cost_a = &move->cost_a;
	cost_b = &move->cost_b;
	while (*cost_a < 0 && *cost_b < 0)
	{
		rrr(a, b, stats);
		(*cost_a)++;
		(*cost_b)++;
	}
}

void	rotate_a(t_stack *a, t_stats *stats, t_move *move)
{
	int	*cost_a;

	if (!a || !a->head || !stats || !move)
		return ;
	cost_a = &move->cost_a;
	while (*cost_a > 0)
	{
		ra(a, stats);
		(*cost_a)--;
	}
	while (*cost_a < 0)
	{
		rra(a, stats);
		(*cost_a)++;
	}
}

void	rotate_b(t_stack *b, t_stats *stats, t_move *move)
{
	int	*cost_b;

	if (!b || !b->head || !stats || !move)
		return ;
	cost_b = &move->cost_b;
	while (*cost_b > 0)
	{
		rb(b, stats);
		(*cost_b)--;
	}
	while (*cost_b < 0)
	{
		rrb(b, stats);
		(*cost_b)++;
	}
}

void	rotate_min_to_top(t_stack *a, t_stats *stats)
{
	int	pos;

	if (!a || !a->head || !stats)
		return ;
	pos = find_min_position(a);
	if (pos <= a->size / 2)
	{
		while (pos-- > 0)
			ra(a, stats);
	}
	else
	{
		pos = a->size - pos;
		while (pos-- > 0)
			rra(a, stats);
	}
}
