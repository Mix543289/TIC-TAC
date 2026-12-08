/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_swap.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcharbon <dcharbon@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 15:17:07 by dcharbon          #+#    #+#             */
/*   Updated: 2026/12/08 15:17:07 by dcharbon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

static void	swap(t_stack *x)
{
	t_node	*first;
	t_node	*second;
	t_node	*third;

	first = x->head;
	second = first->next;
	third = NULL;
	if (second->next)
	{
		third = second->next;
		third->prev = first;
	}
	second->prev = NULL;
	second->next = first;
	first->prev = second;
	first->next = third;
	x->head = second;
	if (!third)
		x->tail = first;
}

void	sa(t_stack *a, t_stats *stats)
{
	if (!a || !a->head || !a->head->next)
		return ;
	swap(a);
	if (!stats)
		return ;
	if (stats->write == 0)
		write(1, "sa\n", 3);
	bench_add(stats, 0);
	return ;
}

void	sb(t_stack *b, t_stats *stats)
{
	if (!b || !b->head || !b->head->next)
		return ;
	swap(b);
	if (!stats)
		return ;
	if (stats->write == 0)
		write(1, "sb\n", 3);
	bench_add(stats, 1);
	return ;
}

void	ss(t_stack *a, t_stack *b, t_stats *stats)
{
	if ((!a || !a->head || !a->head->next)
		&& (!b || !b->head || !b->head->next))
		return ;
	if (a && a->head && a->head->next)
		swap(a);
	if (b && b->head && b->head->next)
		swap(b);
	if (!stats)
		return ;
	if (stats->write == 0)
		write(1, "ss\n", 3);
	bench_add(stats, 2);
	return ;
}
