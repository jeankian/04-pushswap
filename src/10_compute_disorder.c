/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   10_compute_disorder.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkian <jkian@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 15:21:33 by jkian             #+#    #+#             */
/*   Updated: 2026/12/13 16:02:57 by jkian            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
# include <stdlib.h>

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

void	compute_disorder_pct(t_data *data)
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