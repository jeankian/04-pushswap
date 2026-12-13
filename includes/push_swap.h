/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkian <jkian@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/10 12:37:31 by xin-jili          #+#    #+#             */
/*   Updated: 2026/12/13 16:09:08 by jkian            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

typedef struct s_stack
{
	int				content;
	int				index;
	struct s_stack	*next;
}	t_stack;

typedef struct s_ops
{
	int			count_sa;
	int			count_sb;
	int			count_ss;
	int			count_pa;
	int			count_pb;
	int			count_ra;
	int			count_rb;
	int			count_rr;
	int			count_rra;
	int			count_rrb;
	int			count_rrr;
	int			count_total;
}	t_ops;

//ft_bzero sets default to 0
//strategy: 0 = adaptive, 1 = simple, 2 = medium, 3 = complex
//bench: 0 = no bench, 1 = bench
typedef struct s_data
{
	t_stack	*stack_a;
	t_stack	*stack_b;
	t_ops	operations;
	int		disorder_pct;
	int		bench;
	int		strategy;
	char	*strategy_name;
}	t_data;

//parsing
int		process_args(int argc, char **argv, t_data *data);
void	print_stack(t_stack *stack);

//parsing utils
int		save_flags(char *argv, t_data *data);
void	*cleanup_tree(char **tree);
int		is_int(char *argv);
int		*str_to_int_array(char **numstr, int array_size);
int		is_not_dup(int *array, int array_size);

//create stacks utils
t_stack	*ft_stack_new(int content);
t_stack	*ft_stack_last(t_stack *stack);
void	ft_stack_addback(t_stack **stack, t_stack *new_element);
void	ft_stack_addfront(t_stack **stack, t_stack *new_element);
void	ft_stack_clear(t_stack **stack);

//create index stacks
t_stack	*build_stack(int *array, int array_size);
void	index_stack(t_stack *stack, int *array, int array_size);

//sort array utils
void	quicksort_array(int *array, int low, int high);

int		get_stack_size(t_stack *stack);
void	rotate_to_top_a(t_data *data, int target_distance);
int		distance_from_top(t_stack *stack_a, int target);

//operations
void	pa(t_data *data);
void	pb(t_data *data);
void	rra(t_data *data);
void	rrb(t_data *data);
void	rrr(t_data *data);
void	sa(t_data *data);
void	sb(t_data *data);
void	ss(t_data *data);
void	ra(t_data *data);
void	rb(t_data *data);
void	rr(t_data *data);

void	compute_disorder_pct(t_data *data);

//simple algorithm
void	simple_algo(t_data *data);

int		is_sorted(t_data *data);
void	sort_two(t_data *data);
void	sort_three(t_data *data, int stack_size);
void	sort_four_five(t_data *data, int stack_size);
void	small_num_algo(t_data *data);

//medium algo
int		get_chunk_size(int n);
int		find_first_pos(t_stack *stack, int lo, int hi);
int		find_last_pos(t_stack *stack, int lo, int hi);
void	medium_algo(t_data *data);

//complex algo
void	complex_algo(t_data *data);

//adaptive algo
void	adaptive_algo(t_data *data);

//algo utils
int		get_stack_size(t_stack *stack);

//bench
void	print_bench(t_data *data);

void	pick_algorithm(t_data *data);

#endif