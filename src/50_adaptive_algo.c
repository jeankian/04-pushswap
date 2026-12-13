/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   30_adaptive_algo.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkian <jkian@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 16:58:09 by jkian             #+#    #+#             */
/*   Updated: 2026/12/05 16:58:09 by jkian            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	set_adaptive_strategy_name(t_data *data)
{
	if (data->disorder_pct < 2000)
		data->strategy_name = "Adaptive (Simple) / O(n^2)";
	else if (data->disorder_pct < 5000)
		data->strategy_name = "Adaptive (Medium) / O(n*sqrt(n))";
	else
		data->strategy_name = "Adaptive (Complex) / O(n log n)";
}

void	adaptive_algo(t_data *data)
{
	int	stack_a_size;

	set_adaptive_strategy_name(data);
	stack_a_size = get_stack_size(data->stack_a);
	if (stack_a_size <= 5)
		small_num_algo(data);
	else if (data->disorder_pct < 2000)
		simple_algo(data);
	else if (data->disorder_pct < 5000)
		medium_algo(data);
	else
		complex_algo(data);
}
