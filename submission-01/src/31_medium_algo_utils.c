/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   31_medium_algo_utils.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkian <jkian@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 16:58:22 by jkian             #+#    #+#             */
/*   Updated: 2026/12/13 15:47:03 by jkian            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
# include <stdlib.h>

int	get_chunk_size(int n)
{
	int	chunk_size;

	if (n == 0)
		return (1);
	chunk_size = 0;
	while ((chunk_size + 1) * (chunk_size + 1) <= n)
		chunk_size++;
	return (chunk_size);
}

static int	is_index_in_range(int index, int lo, int hi)
{
	return (index >= lo && index <= hi);
}

int	find_first_pos(t_stack *stack, int lo, int hi)
{
	int	position;

	position = 0;
	while (stack != NULL)
	{
		if (is_index_in_range(stack->index, lo, hi))
			return (position);
		stack = stack->next;
		position++;
	}
	return (-1);
}

int	find_last_pos(t_stack *stack, int lo, int hi)
{
	int	position;
	int	last_found;

	position = 0;
	last_found = -1;
	while (stack != NULL)
	{
		if (is_index_in_range(stack->index, lo, hi))
			last_found = position;
		stack = stack->next;
		position++;
	}
	return (last_found);
}
