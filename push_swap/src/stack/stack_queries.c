#include "../../include/push_swap.h"

int	stack_is_sorted(const t_stack *stack)
{
	const t_node	*node;

	if (!stack)
		return (0);
	node = stack->head;
	while (node && node->next)
	{
		if (node->value > node->next->value)
			return (0);
		node = node->next;
	}
	return (1);
}
