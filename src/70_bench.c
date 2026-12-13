/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   70_bench.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xin-jili <xin-jili@student.42kl.edu.my>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 16:57:28 by jkian             #+#    #+#             */
/*   Updated: 2026/12/13 17:45:35 by xin-jili         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include "libft.h"

static void	print_disorder(t_data *data)
{
	int	d;
	int	m;

	ft_putstr_fd("[bench] disorder:  ", 2);
	d = data->disorder_pct / 100;
	ft_putnbr_fd(d, 2);
	ft_putchar_fd('.', 2);
	m = data->disorder_pct % 100;
	if (m < 10)
		ft_putchar_fd('0', 2);
	ft_putnbr_fd(m, 2);
	ft_putchar_fd('%', 2);
	ft_putchar_fd('\n', 2);
}

static void	print_count(char *label, int count)
{
	ft_putstr_fd(label, 2);
	ft_putnbr_fd(count, 2);
	ft_putstr_fd("  ", 2);
}

void	print_bench(t_data *data)
{
	if (data->bench == 1)
	{
		print_disorder(data);
		ft_putstr_fd("[bench] strategy:  ", 2);
		ft_putstr_fd(data->strategy_name, 2);
		ft_putchar_fd('\n', 2);
		ft_putstr_fd("[bench] total_ops:  ", 2);
		ft_putnbr_fd(data->operations.count_total, 2);
		ft_putchar_fd('\n', 2);
		print_count("[bench] sa:  ", data->operations.count_sa);
		print_count("sb:  ", data->operations.count_sb);
		print_count("ss:  ", data->operations.count_ss);
		print_count("pa:  ", data->operations.count_pa);
		print_count("pb:  ", data->operations.count_pb);
		ft_putchar_fd('\n', 2);
		print_count("[bench] ra:  ", data->operations.count_ra);
		print_count("rb:  ", data->operations.count_rb);
		print_count("rr:  ", data->operations.count_rr);
		print_count("rra:  ", data->operations.count_rra);
		print_count("rrb:  ", data->operations.count_rrb);
		print_count("rrr:  ", data->operations.count_rrr);
		ft_putchar_fd('\n', 2);
	}
}
