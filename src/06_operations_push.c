/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   06_operations_push.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xin-jili <xin-jili@student.42kl.edu.my>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/14 13:31:46 by xin-jili          #+#    #+#             */
/*   Updated: 2026/12/17 00:05:39 by xin-jili         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include "libft.h"

void	push(t_stack **stack_1, t_stack **stack_2)
{
	t_stack	*temp;

	if (!(*stack_1))
		return ;
	temp = (*stack_1)->next;
	ft_stack_addfront(stack_2, *stack_1);
	*stack_1 = temp;
}

void	pa(t_data *data)
{
	push(&data->stack_b, &data->stack_a);
	data->operations.count_pa++;
	data->operations.count_total++;
	ft_putstr_fd("pa\n", 1);
}

void	pb(t_data *data)
{
	push(&data->stack_a, &data->stack_b);
	data->operations.count_pb++;
	data->operations.count_total++;
	ft_putstr_fd("pb\n", 1);
}
