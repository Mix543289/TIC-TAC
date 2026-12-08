/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_complex_exect.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcharbon <dcharbon@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 15:19:24 by dcharbon          #+#    #+#             */
/*   Updated: 2026/12/08 15:19:24 by dcharbon         ###   ########.fr       */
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
