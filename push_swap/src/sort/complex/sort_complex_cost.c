/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   sort_complex_cost.c                               :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: username <username@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/01 02:36:05 by username         #+#    #+#              */
/*   Updated: 2026/12/01 02:36:59 by username        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/push_swap.h"

int	get_cost(int pos, int size)
{
	if (size <= 1 || pos < 0 || pos >= size)
		return (0);
	if (pos <= size / 2)
		return (pos);
	return (pos - size);
}

int	get_total_cost(int cost_a, int cost_b)
{
	if (cost_a > 0 && cost_b > 0)
		return (ft_max(cost_a, cost_b));
	if (cost_a < 0 && cost_b < 0)
		return (ft_max(ft_abs(cost_a), ft_abs(cost_b)));
	return (ft_abs(cost_a) + ft_abs(cost_b));
}

void	update_best(t_move *best, t_move current, int *best_cost)
{
	if (current.total < *best_cost)
	{
		*best_cost = current.total;
		*best = current;
	}
}

t_move	find_best_move(t_stack *a, t_stack *b)
{
	t_node	*node;
	t_move	best;
	t_move	current;
	int		pos;
	int		best_cost;

	ft_bzero(&best, sizeof(best));
	pos = 0;
	best_cost = INT_MAX;
	if (!a || !a->head || !b || !b->head)
		return (best);
	node = a->head;
	while (node)
	{
		current.pos_a = pos;
		current.pos_b = find_target_b(b, node->rank);
		current.cost_a = get_cost(pos, a->size);
		current.cost_b = get_cost(current.pos_b, b->size);
		current.total = get_total_cost(current.cost_a, current.cost_b);
		update_best(&best, current, &best_cost);
		node = node->next;
		pos++;
	}
	return (best);
}

int	get_back_cost(t_stack *a, t_stack *b, t_move *move)
{
	if (!a || !a->head || !b || !b->head || !move)
		return (0);
	move->pos_a = find_target_a(a, b->head->rank);
	move->pos_b = 0;
	move->cost_a = get_cost(move->pos_a, a->size);
	move->cost_b = get_cost(move->pos_b, b->size);
	move->total = get_total_cost(move->cost_a, move->cost_b);
	return (1);
}
