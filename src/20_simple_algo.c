/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   20_simple_algo.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xin-jili <xin-jili@student.42kl.edu.my>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 17:23:52 by xin-jili          #+#    #+#             */
/*   Updated: 2026/12/16 23:44:21 by xin-jili         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include "libft.h"

void	rotate_to_top_a(t_data *data, int target_distance)
{
	int		stack_size;
	int		moves_required;

	moves_required = 0;
	stack_size = get_stack_size(data->stack_a);
	if (target_distance > stack_size / 2)
	{
		moves_required = stack_size - target_distance;
		while (moves_required--)
			rra(data);
	}
	else
	{
		moves_required = target_distance;
		while (moves_required--)
			ra(data);
	}
}

int	distance_from_top(t_stack *stack_a, int target)
{
	int	distance;

	distance = 0;
	while (stack_a != NULL && stack_a->index != target)
	{
		stack_a = stack_a->next;
		distance++;
	}
	return (distance);
}

void	simple_algo(t_data *data)
{
	int	target;
	int	target_distance;
	int	stack_size;

	if (data->wrong_pairs == 0)
		return ;
	stack_size = get_stack_size(data->stack_a);
	if (stack_size <= 5)
	{
		small_num_algo(data);
		return ;
	}
	target = 0;
	while (data->stack_a != NULL)
	{
		target_distance = distance_from_top(data->stack_a, target);
		rotate_to_top_a(data, target_distance);
		pb(data);
		target++;
	}
	while (data->stack_b)
		pa(data);
}
