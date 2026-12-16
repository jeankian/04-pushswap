/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   03_create_index_stacks.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xin-jili <xin-jili@student.42kl.edu.my>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/10 12:37:18 by xin-jili          #+#    #+#             */
/*   Updated: 2026/12/16 19:08:56 by xin-jili         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdlib.h>

static void	sort_array(int *array, int array_size)
{
	quicksort_array(array, 0, array_size - 1);
}

t_stack	*build_stack(int *array, int array_size)
{
	int		i;
	t_stack	*stack;
	t_stack	*new_element;

	i = 0;
	stack = NULL;
	while (i < array_size)
	{
		new_element = ft_stack_new(array[i]);
		if (!new_element)
		{
			ft_stack_clear(&stack);
			return (NULL);
		}
		ft_stack_addback(&stack, new_element);
		i++;
	}
	return (stack);
}

static int	find_index(int content, int *array, int array_size)
{
	int	index;

	index = 0;
	while (index < array_size)
	{
		if (content == array[index])
			break ;
		index++;
	}
	return (index);
}

void	index_stack(t_stack *stack, int *array, int array_size)
{
	int	index;

	sort_array(array, array_size);
	while (stack != NULL)
	{
		index = find_index(stack->content, array, array_size);
		stack->index = index;
		stack = stack->next;
	}
}
