/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   60_algo_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkian <jkian@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 15:47:28 by jkian             #+#    #+#             */
/*   Updated: 2026/12/13 16:19:15 by jkian            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
# include <stdlib.h>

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