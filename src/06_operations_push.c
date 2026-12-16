/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   06_operations_push.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkian <jkian@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/14 13:31:46 by xin-jili          #+#    #+#             */
/*   Updated: 2026/12/17 00:32:15 by jkian            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include "libft.h"

static void	push(t_stack **stack_1, t_stack **stack_2)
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
