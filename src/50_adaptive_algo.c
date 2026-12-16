/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   50_adaptive_algo.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xin-jili <xin-jili@student.42kl.edu.my>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 00:12:50 by xin-jili          #+#    #+#             */
/*   Updated: 2026/12/17 00:12:50 by xin-jili         ###   ########.fr       */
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
	set_adaptive_strategy_name(data);
	if (data->disorder_pct < 2000)
		simple_algo(data);
	else if (data->disorder_pct < 5000)
		medium_algo(data);
	else
		complex_algo(data);
}
