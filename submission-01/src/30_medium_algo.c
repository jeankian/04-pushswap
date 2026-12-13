/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   20_medium_algo.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkian <jkian@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 16:58:28 by jkian             #+#    #+#             */
/*   Updated: 2026/12/05 16:58:28 by jkian            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
# include <stdlib.h>

static void	bring_to_top_a(t_data *data, int lo, int hi)
{
	int	first_pos;
	int	last_pos;
	int	top_cost;
	int	bot_cost;

	first_pos = find_first_pos(data->stack_a, lo, hi);
	if (first_pos == -1)
		return;
	last_pos = find_last_pos(data->stack_a, lo, hi);
	top_cost = first_pos;
	bot_cost = get_stack_size(data->stack_a) - last_pos;
	if (top_cost <= bot_cost)
	{
		while (top_cost > 0)
		{
			ra(data);
			top_cost--;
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
	while(data->stack_a != NULL)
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
	int	stack_b_size;
	int	lo_n_hi;
	int	first_pos;
	int	top_cost;
	int	bot_cost;

	stack_b_size = get_stack_size(data->stack_b);
	lo_n_hi = stack_b_size - 1;
	first_pos = find_first_pos(data->stack_b, lo_n_hi, lo_n_hi);
	if (first_pos == -1)
		return;
	top_cost = first_pos;
	bot_cost = stack_b_size - first_pos;
	if (top_cost <= bot_cost)
	{
		while (top_cost > 0)
		{
			rb(data);
			top_cost--;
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
	while(data->stack_b != NULL)
	{
		bring_to_top_b(data);
		pa(data);
	}
}

void	medium_algo(t_data *data)
{
	push_chunks_to_b(data);
	push_chunks_to_a(data);
}
