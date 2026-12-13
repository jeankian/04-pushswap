#include "push_swap.h"

int	get_stack_size(t_stack *stack)
{
	t_stack	*ptr;
	int	stack_size;

	ptr = stack;
	stack_size = 0;
	while (ptr != NULL)
	{
		ptr = ptr->next;
		stack_size++;
	}
	return (stack_size);
}