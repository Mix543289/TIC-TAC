/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   sort_complex_exect.c                              :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: username <username@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/01 02:36:08 by username         #+#    #+#              */
/*   Updated: 2026/12/01 02:37:38 by username        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/push_swap.h"

void	execute_move(t_stack *a, t_stack *b,
	t_stats	*stats, t_move move)
{
	if (!a || !a->head || !b || !b->head || !stats)
		return ;
	rotate_both_up(a, b, stats, &move);
	rotate_both_down(a, b, stats, &move);
	rotate_a(a, stats, &move);
	rotate_b(b, stats, &move);
	pb(a, b, stats);
}

void	execute_move_back(t_stack *a, t_stack *b,
	t_stats	*stats, t_move move)
{
	if (!a || !a->head || !b || !b->head || !stats)
		return ;
	rotate_both_up(a, b, stats, &move);
	rotate_both_down(a, b, stats, &move);
	rotate_a(a, stats, &move);
	rotate_b(b, stats, &move);
	pa(a, b, stats);
}
