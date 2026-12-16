/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   40_complex_algo.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xin-jili <xin-jili@student.42kl.edu.my>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 17:27:01 by xin-jili          #+#    #+#             */
/*   Updated: 2026/12/16 19:03:49 by xin-jili         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include "libft.h"

static int	find_max_bits(int stack_size)
{
	int	max_index_num;
	int	max_bits;

	max_index_num = stack_size - 1;
	max_bits = 0;
	while ((max_index_num >> max_bits) != 0)
		max_bits++;
	return (max_bits);
}

static void	radix_sort(t_data *data)
{
	int	stack_size;
	int	max_bits;
	int	i;
	int	j;

	stack_size = get_stack_size(data->stack_a);
	if (stack_size < 2)
		return ;
	max_bits = find_max_bits(stack_size);
	i = 0;
	while (i < max_bits)
	{
		j = 0;
		while (j < stack_size)
		{
			if (((data->stack_a->index >> i) & 1) == 1)
				ra(data);
			else
				pb(data);
			j++;
		}
		while (data->stack_b != NULL)
			pa(data);
		i++;
	}
}

void	complex_algo(t_data *data)
{
	int	stack_size;

	stack_size = get_stack_size(data->stack_a);
	if (stack_size <= 5)
	{
		small_num_algo(data);
		return ;
	}
	radix_sort(data);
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
// 	complex_algo(&data);
// 	ft_printf("\n");
// 	print_stack(data.stack_a);
// 	ft_stack_clear(&data.stack_a);
// 	return(0);
// }