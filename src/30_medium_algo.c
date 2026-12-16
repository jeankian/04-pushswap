/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   30_medium_algo.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xin-jili <xin-jili@student.42kl.edu.my>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 00:13:51 by xin-jili          #+#    #+#             */
/*   Updated: 2026/12/17 00:13:51 by xin-jili         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdlib.h>

static void	bring_to_top_a(t_data *data, int lo, int hi)
{
	int	first_pos;
	int	last_pos;
	int	bot_cost;

	first_pos = find_first_pos(data->stack_a, lo, hi);
	if (first_pos == -1)
		return ;
	last_pos = find_last_pos(data->stack_a, lo, hi);
	bot_cost = get_stack_size(data->stack_a) - last_pos;
	if (first_pos <= bot_cost)
	{
		while (first_pos > 0)
		{
			ra(data);
			first_pos--;
		}
	}
	else
	{
		while (bot_cost > 0)
		{
			rra(data);
			bot_cost--;
		}
	}
}

static void	push_chunks_to_b(t_data *data)
{
	int	lo;
	int	hi;
	int	stack_a_size;
	int	chunk_size;
	int	pushed;

	stack_a_size = get_stack_size(data->stack_a);
	chunk_size = get_chunk_size(stack_a_size);
	lo = 0;
	hi = chunk_size - 1;
	pushed = 0;
	while (data->stack_a != NULL)
	{
		bring_to_top_a(data, lo, hi);
		pb(data);
		pushed++;
		if (pushed == hi + 1)
		{
			lo = lo + chunk_size;
			hi = hi + chunk_size;
		}
	}
}

static void	bring_to_top_b(t_data *data)
{
	int	stk_b_size;
	int	first_pos;
	int	bot_cost;

	stk_b_size = get_stack_size(data->stack_b);
	first_pos = find_first_pos(data->stack_b, stk_b_size - 1, stk_b_size - 1);
	if (first_pos == -1)
		return ;
	bot_cost = stk_b_size - first_pos;
	if (first_pos <= bot_cost)
	{
		while (first_pos > 0)
		{
			rb(data);
			first_pos--;
		}
	}
	else
	{
		while (bot_cost > 0)
		{
			rrb(data);
			bot_cost--;
		}
	}
}

static void	push_chunks_to_a(t_data *data)
{
	while (data->stack_b != NULL)
	{
		bring_to_top_b(data);
		pa(data);
	}
}

void	medium_algo(t_data *data)
{
	int	stack_size;

	if (data->wrong_pairs == 0)
		return ;
	stack_size = get_stack_size(data->stack_a);
	if (stack_size <= 5)
	{
		small_num_algo(data);
		return ;
	}
	push_chunks_to_b(data);
	push_chunks_to_a(data);
}
