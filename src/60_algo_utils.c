/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   60_algo_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xin-jili <xin-jili@student.42kl.edu.my>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 15:47:28 by jkian             #+#    #+#             */
/*   Updated: 2026/12/13 17:45:27 by xin-jili         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdlib.h>

int	get_stack_size(t_stack *stack)
{
	t_stack	*ptr;
	int		stack_size;

	ptr = stack;
	stack_size = 0;
	while (ptr != NULL)
	{
		ptr = ptr->next;
		stack_size++;
	}
	return (stack_size);
}
