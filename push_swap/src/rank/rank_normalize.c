#include "../../include/push_swap.h"

int	rank_normalize(t_stack *stack)
{
	t_node	*node;
	t_node	*other;

	if (!stack)
		return (0);
	node = stack->head;
	while (node)
	{
		node->rank = 0;
		other = stack->head;
		while (other)
		{
			if (other->value < node->value)
				node->rank++;
			other = other->next;
		}
		node = node->next;
	}
	return (1);
}
