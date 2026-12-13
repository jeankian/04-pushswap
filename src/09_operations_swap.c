/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   09_operations_swap.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xin-jili <xin-jili@student.42kl.edu.my>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 17:23:08 by xin-jili          #+#    #+#             */
/*   Updated: 2026/12/13 17:23:09 by xin-jili         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include "libft.h"

static void	swap_top(t_stack **stack)
{
	t_stack	*first;
	t_stack	*second;

	if (stack == NULL)
		return ;
	first = *stack;
	if (first == NULL || first->next == NULL)
		return ;
	second = first->next;
	first->next = second->next;
	second->next = first;
	*stack = second;
}

void	sa(t_data *data)
{
	swap_top(&data->stack_a);
	data->operations.count_sa++;
	data->operations.count_total++;
	ft_putstr_fd("sa\n", 1);
}

void	sb(t_data *data)
{
	swap_top(&data->stack_b);
	data->operations.count_sb++;
	data->operations.count_total++;
	ft_putstr_fd("sb\n", 1);
}

void	ss(t_data *data)
{
	swap_top(&data->stack_a);
	swap_top(&data->stack_b);
	data->operations.count_ss++;
	data->operations.count_total++;
	ft_putstr_fd("ss\n", 1);
}
