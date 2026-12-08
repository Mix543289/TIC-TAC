/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_complex_target.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcharbon <dcharbon@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 15:19:34 by dcharbon          #+#    #+#             */
/*   Updated: 2026/12/08 15:19:34 by dcharbon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/push_swap.h"

int	find_max_position(t_stack *b)
{
	t_node	*node;
	int		rank;
	int		pos;
	int		i;

	if (!b || !b->head)
		return (0);
	node = b->head;
	rank = node->rank;
	pos = 0;
	i = 0;
	while (node)
	{
		if (node->rank > rank)
		{
			rank = node->rank;
			pos = i;
		}
		node = node->next;
		i++;
	}
	return (pos);
}

int	find_target_b(t_stack *b, int rank)
{
	t_node	*node;
	int		target;
	int		pos;
	int		i;

	if (!b || !b->head)
		return (0);
	node = b->head;
	target = -1;
	pos = 0;
	i = 0;
	while (node)
	{
		if (node->rank < rank && (target == -1 || node->rank > target))
		{
			target = node->rank;
			pos = i;
		}
		node = node->next;
		i++;
	}
	if (target == -1)
		pos = find_max_position(b);
	return (pos);
}

int	find_min_position(t_stack *a)
{
	t_node	*node;
	int		rank;
	int		pos;
	int		i;

	if (!a || !a->head)
		return (0);
	node = a->head;
	rank = node->rank;
	pos = 0;
	i = 0;
	while (node)
	{
		if (node->rank < rank)
		{
			rank = node->rank;
			pos = i;
		}
		node = node->next;
		i++;
	}
	return (pos);
}

int	find_target_a(t_stack *a, int rank)
{
	t_node	*node;
	int		target;
	int		pos;
	int		i;

	if (!a || !a->head)
		return (0);
	node = a->head;
	target = -1;
	pos = 0;
	i = 0;
	while (node)
	{
		if (node->rank > rank && (target == -1 || node->rank < target))
		{
			target = node->rank;
			pos = i;
		}
		node = node->next;
		i++;
	}
	if (target == -1)
		pos = find_min_position(a);
	return (pos);
}
