#include "push_swap.h"
// cc42 main.c 01_parsing.c 02_parsing_utils.c 20_medium_algo.c 21_medium_algo_utils.c 30_adaptive_algo.c 40_bench.c create_index_stacks.c create_stacks_utils.c stack_utils.c sort_array_utils.c operations_push.c operations_swap.c operations_rotate.c operations_reverse_rotate.c -I ./printf -I ./libft -L ./printf -L ./libft -lftprintf -lft -o asdf

int	main(void)
{
	int	array [] = {1, 23, 0, 5, 3, 2, 6, 4, 7};
	// int	array [] = {1, 7};
	t_data	data;
	t_stack *ptr;
	// int	wrong_pairs;

	ft_bzero(&data,sizeof(data));
	data.bench = 1;
	data.stack_a = build_stack(array, 9);
	index_stack(data.stack_a, array, 9);
	// data.stack_a = build_stack(array, 2);
	// index_stack(data.stack_a, array, 2);

	ptr = data.stack_a;
	ft_printf("stack a:");
	while(ptr != NULL)
	{
		ft_printf("%d, ", ptr->index);
		ptr = ptr->next;
	}
	ft_printf("\n");

	// wrong_pairs = count_wrong_pairs(&data);
	// ft_printf("%d", wrong_pairs);

	pick_algorithm(&data);

	ft_printf("%d\n", data.disorder_pct);

	ptr = data.stack_a;
	ft_printf("stack a:");
	while(ptr != NULL)
	{
		ft_printf("%d, ", ptr->index);
		ptr = ptr->next;
	}
	ft_printf("\n");

	ft_printf("%s\n", data.strategy_name);
	print_bench(&data);

	ft_stack_clear(&data.stack_a);
	ft_stack_clear(&data.stack_b);
	return (0);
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
// 	sa(&data);
// 	print_stack(data.stack_a);

// 	ft_stack_clear(&data.stack_a);
// 	return(0);
// }


// int	main()
// {
// 	int	array [] = {1, 23, 0, 5, 3, 2, 6, 4, 7};
// 	t_data	data;
// 	t_stack *ptr;
// 	// int lo = 2;
// 	// int hi = 3;

// 	ft_bzero(&data,sizeof(data));

// 	data.stack_a = build_stack(array, 9);
// 	index_stack(data.stack_a, array, 9);



// 	ptr = data.stack_a;
// 	ft_printf("stack a:");
// 	while(ptr != NULL)
// 	{
// 		ft_printf("%d, ", ptr->index);
// 		ptr = ptr->next;
// 	}
// 	ft_printf("\n");




// 	push_chunks_to_b(&data);

// 	ptr = data.stack_a;
// 	ft_printf("stack a:");
// 	while(ptr != NULL)
// 	{
// 		ft_printf("%d, ", ptr->index);
// 		ptr = ptr->next;
// 	}
// 	ft_printf("\n");
// 	ptr = data.stack_b;
// 	ft_printf("stack b:");
// 	while(ptr != NULL)
// 	{
// 		ft_printf("%d, ", ptr->index);
// 		ptr = ptr->next;
// 	}
// 	ft_printf("\n");




// 	push_chunks_to_a(&data);

// 	ptr = data.stack_b;
// 	ft_printf("stack b:");
// 	while(ptr != NULL)
// 	{
// 		ft_printf("%d, ", ptr->index);
// 		ptr = ptr->next;
// 	}
// 	ft_printf("\n");
// 	ptr = data.stack_a;
// 	ft_printf("stack a:");
// 	while(ptr != NULL)
// 	{
// 		ft_printf("%d, ", ptr->index);
// 		ptr = ptr->next;
// 	}
// 	ft_printf("\n");

// 	// ft_printf("%d\n", get_stack_size(ptr));
// 	// ft_printf("%d\n", get_stack_size(NULL));

// 	// ft_printf("%d\n", get_chunk_size(500));

// 	// ft_printf("%d\n", is_index_in_range(0, lo, hi));
// 	// ft_printf("first seen at position: %d\n", find_first_pos(ptr, lo, hi));
// 	// ft_printf("last seen at position: %d\n", find_last_pos(ptr, lo, hi));

// 	ft_stack_clear(&data.stack_a);
// 	ft_stack_clear(&data.stack_b);
// 	return (0);
// }