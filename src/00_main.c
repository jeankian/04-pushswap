/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   00_main.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xin-jili <xin-jili@student.42kl.edu.my>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 14:55:20 by jkian             #+#    #+#             */
/*   Updated: 2026/12/13 17:18:41 by xin-jili         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include "libft.h"

void	pick_algorithm(t_data *data)
{
	compute_disorder_pct(data);
	if (data->disorder_pct == 0)
	{
		data->strategy_name = "N/A";
		return ;
	}
	if (data->strategy == 1)
	{
		data->strategy_name = "Simple / O(n^2)";
		simple_algo(data);
	}
	else if (data->strategy == 2)
	{
		data->strategy_name = "Medium / O(n*sqrt(n))";
		medium_algo(data);
	}
	else if (data->strategy == 3)
	{
		data->strategy_name = "Complex / O(n log n)";
		complex_algo(data);
	}
	else
		adaptive_algo(data);
}

int	main(int argc, char **argv)
{
	t_data	data;

	ft_bzero(&data, sizeof(data));
	if (!process_args(argc, argv, &data))
	{
		ft_putstr_fd("Error\n", 2);
		return (1);
	}
	pick_algorithm(&data);
	print_bench(&data);
	ft_stack_clear(&data.stack_a);
	return (0);
}
