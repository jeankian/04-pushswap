/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   20_simple_algo.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xin-jili <xin-jili@student.42kl.edu.my>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 17:23:52 by xin-jili          #+#    #+#             */
/*   Updated: 2026/12/16 18:55:35 by xin-jili         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include "libft.h"

void	rotate_to_top_a(t_data *data, int target_distance, int stack_size)
{
	int		moves_required;

	moves_required = 0;
	if (target_distance >= stack_size / 2)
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
		rotate_to_top_a(data, target_distance, stack_size);
		pb(data);
		target++;
	}
	while (data->stack_b)
		pa(data);
}

// int	main(int argc, char **argv)
// {
// 	t_data	data;

// 	ft_bzero(&data,sizeof(data));

// 	if (process_args(argc, argv, &data.stack_a) == 1)
// 		ft_printf("Parsing successful\n");
// 	else
// 		ft_printf("Parsing failed\n");

// 	t_stack	*ptr = data.stack_a;

// 	while (ptr != NULL)
// 	{
// 		ft_printf("%d, ", ptr->index);
// 		ptr = ptr->next;
// 	}

// 	ft_printf("\n");
// 	print_stack(data.stack_a);
// 	simple_algo(&data);
// 	ft_printf("\n");
// 	print_stack(data.stack_a);
// 	ft_stack_clear(&data.stack_a);
// 	return(0);
// }