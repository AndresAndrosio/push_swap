/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_push_swap.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jcervera <jcervera@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/05 21:11:24 by jcervera          #+#    #+#             */
/*   Updated: 2026/12/11 04:01:47 by arozados         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_push_swap.h"

static int	is_strategy(char *strategy, char *name)
{
	return (ft_strncmp(strategy, name, ft_strlen(name) + 1) == 0);
}

/*
 * Picks the algorithm that needs fewer operations. Radix only wins on big
 * inputs (more than ADAPTIVE_RADIX_MIN) that are far from sorted.
 */
static void	sort_adaptive(t_stack **a, t_stack **b, int *operation_amount)
{
	if (lstsize(*a) <= 5)
		sort_small(a, b, operation_amount);
	else if (lstsize(*a) <= ADAPTIVE_RADIX_MIN || is_mostly_sorted(*a))
		selection_sort(a, b, operation_amount);
	else if (!radix_sort(a, b, operation_amount))
		ft_putendl_fd("Error", 2);
}

static void	execute_sorting(char *strategy, t_stack **a)
{
	t_stack	*b;
	int		operation_amount;

	b = NULL;
	operation_amount = 0;
	if (is_sorted(*a))
		return ;
	if (is_strategy(strategy, "--simple"))
		selection_sort(a, &b, &operation_amount);
	else if (is_strategy(strategy, "--medium"))
		write(1, "medium execution", ft_strlen("medium execution"));
	else if (is_strategy(strategy, "--complex"))
	{
		if (!radix_sort(a, &b, &operation_amount))
			ft_putendl_fd("Error", 2);
	}
	else
		sort_adaptive(a, &b, &operation_amount);
	clear_lst(&b);
}

int	main(int argc, char *argv[])
{
	static char	*strategies[4];
	t_flags_info flag_info;
	t_stack	*a;
	strategies[0] = "--simple";
	strategies[1] = "--medium";
	strategies[2] = "--complex";
	strategies[3] = "--adaptive";

	a = NULL;
	flag_info = get_flag_info_and_check(argc, argv);
	if (!check_numbers(argc, argv, flag_info.index_last_flag+1))
		return (0);
	convert_args_to_stack(argc, argv, &a, flag_info.index_last_flag+1);
	// if (strategy)
		execute_sorting(flag_info.strategy_flag, &a);
	// else
	// 	execute_sorting("--adaptive", &a);
	if(flag_info.has_bench_flag)
		
	
	clear_lst(&a);
	return (0);
}
