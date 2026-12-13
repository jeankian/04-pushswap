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

static int	count_wrong_pairs(t_data *data)
{
	t_stack	*ptr_outer;
	t_stack	*ptr_inner;
	int		wrong_pairs;

	ptr_outer = data->stack_a;

	if (ptr_outer == NULL)
		return (0);
	wrong_pairs = 0;

	while (ptr_outer->next != NULL)
	{
		ptr_inner = ptr_outer->next;
		while (ptr_inner != NULL)
		{
			if (ptr_outer->index > ptr_inner->index)
				wrong_pairs++;
			ptr_inner = ptr_inner->next;
		}
		ptr_outer = ptr_outer->next;
	}
	return (wrong_pairs);
}

static void	compute_disorder_pct(t_data *data)
{
	int	stack_a_size;
	int	wrong_pairs;
	int	total_pairs;
	int	disorder_pct;

	stack_a_size = get_stack_size(data->stack_a);
	if (stack_a_size <= 1)
		return ;
	wrong_pairs = count_wrong_pairs(data);
	total_pairs = stack_a_size * (stack_a_size - 1) / 2;
	disorder_pct = wrong_pairs * 10000 / total_pairs;
	data->disorder_pct = disorder_pct;
}

static void	set_adaptive_strategy_name(t_data *data)
{
	if (data->disorder_pct < 2000)
		data->strategy_name = "Adaptive (Simple) / O(n^2)";
	else if (data->disorder_pct < 5000)
		data->strategy_name = "Adaptive (Medium) / O(n*sqrt(n))";
	else
		data->strategy_name = "Adaptive (Complex) / O(n log n)";
}

static void	pick_adaptive_algorithm(t_data *data)
{
	int	stack_a_size;

	set_adaptive_strategy_name(data);
	stack_a_size = get_stack_size(data->stack_a);
	if (data->disorder_pct == 0)
		return ;
	else if (stack_a_size == 2)
		ra(data);
	// else if (stack_a_size == 3)
	// 	sort_three(data);
	// else if (stack_a_size == 4)
	// 	sort_four(data);
	// else if (stack_a_size == 5)
	// 	sort_five(data);
	else if (data->disorder_pct < 2000)
		// sort_simple(data);
		ft_printf("sort_simple\n");
	else if (data->disorder_pct < 5000)
	{
		sort_medium(data);
		ft_printf("sorted_medium\n");
	}
	else
		// sort_complex(data);
		ft_printf("sort_complex\n");
}

void	pick_algorithm(t_data *data)
{
	compute_disorder_pct(data);
	if (data->strategy == 1)
	{
		data->strategy_name = "Simple / O(n^2)";
		// sort_simple(data);
	}
	else if (data->strategy == 2)
	{
		data->strategy_name = "Medium / O(n*sqrt(n))";
		sort_medium(data);
	}
	else if (data->strategy == 3)
	{
		data->strategy_name = "Complex / O(n log n)";
		// sort_complex(data);
	}
	else
		pick_adaptive_algorithm(data);
}
