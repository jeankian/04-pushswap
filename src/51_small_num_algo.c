#include "push_swap.h"
#include "libft.h"

int	is_sorted(t_data *data)
{
	t_stack	*ptr;

	ptr = data->stack_a;
	if (ptr == NULL)
		return (0);
	while (ptr->next != NULL)
	{
		if ((ptr->index) > ((ptr->next)->index))
			return (0);
		ptr = ptr->next;
	}
	return (1);
}

void	sort_two(t_data *data)
{
	if (data->stack_a->index != 0)
		sa(data);
}

void	sort_three(t_data *data, int stack_size)
{
	int	highest_index;

	highest_index = stack_size - 1;
	if (data->stack_a->index == highest_index)
		ra(data);
	else if (data->stack_a->next->index == highest_index)
		rra(data);
	if (data->stack_a->index > (data->stack_a->next)->index)
		sa(data);
}

void	sort_four_five(t_data *data, int stack_size)
{
	int	target;
	int	target_distance;

	target = 0;
	if (stack_size == 5)
	{
		while (target < 2)
		{
			target_distance = distance_from_top(data->stack_a, target);
			rotate_to_top_a(data, target_distance);
			pb(data);
			target++;
		}
	}
	else
	{
		target_distance = distance_from_top(data->stack_a, target);
		rotate_to_top_a(data, target_distance);
		pb(data);
	}
	sort_three(data, stack_size);
	while (data->stack_b)
		pa(data);
}

void	small_num_algo(t_data *data)
{
	int	stack_size;

	if (is_sorted(data))
		return ;
	stack_size = get_stack_size(data->stack_a);
	if (stack_size == 2)
		sort_two(data);
	else if (stack_size == 3)
		sort_three(data, stack_size);
	else if (stack_size == 4 || stack_size == 5)
		sort_four_five(data, stack_size);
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
// 	small_num_algo(&data);
// 	ft_printf("\n");
// 	print_stack(data.stack_a);
// 	ft_stack_clear(&data.stack_a);
// 	return(0);
// }