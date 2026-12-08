/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_complex_utils.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcharbon <dcharbon@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 15:19:39 by dcharbon          #+#    #+#             */
/*   Updated: 2026/12/08 15:19:39 by dcharbon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/push_swap.h"

static void	sort_three_case(t_stack *a, t_stats *stats)
{
	rra(a, stats);
	sa(a, stats);
}

void	sort_three(t_stack *a, t_stats *stats)
{
	int	first;
	int	second;
	int	third;

	if (!a || a->size != 3 || !a->head || !stats)
		return ;
	first = a->head->rank;
	second = a->head->next->rank;
	third = a->tail->rank;
	if (first < second && second < third)
		return ;
	if (first > second && second < third && first < third)
		sa(a, stats);
	else if (first < second && second > third && first < third)
		sort_three_case(a, stats);
	else if (first < second && second > third && first > third)
		rra(a, stats);
	else if (first > second && second < third)
		ra(a, stats);
	else
	{
		sa(a, stats);
		rra(a, stats);
	}
}

void	sort_two(t_stack *a, t_stats *stats)
{
	if (!a || a->size != 2 || !a->head || !stats)
		return ;
	if (a->head->rank > a->tail->rank)
		sa(a, stats);
}

void	init_stack_b(t_stack *a, t_stack *b, t_stats *stats)
{
	if (!a || !b || !stats || a->size < 2)
		return ;
	pb(a, b, stats);
	if (a->size > 3)
		pb(a, b, stats);
}
