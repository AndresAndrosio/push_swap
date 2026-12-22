/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_push_swap.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jcervera <jcervera@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/05 21:11:24 by jcervera          #+#    #+#             */
/*   Updated: 2026/12/19 00:00:00 by arozados         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_push_swap.h"

static int	is_strategy(char *strategy, char *name)
{
	return (ft_strncmp(strategy, name, ft_strlen(name) + 1) == 0);
}

/*
 * Picks the algorithm per the disorder regime required by the subject
 * (VI.3.3.4): low disorder sorts in O(n), medium in O(n*sqrt(n)) via
 * chunk_sort, high in O(n log n) via radix_sort.
 */
static void	sort_adaptive(t_stack **a, t_stack **b, t_bench *bench,
		double disorder)
{
	if (lstsize(*a) <= 5)
	{
		sort_small(a, b, bench);
		bench->strategy_name = "adaptive (small sort)";
		bench->strategy_complexity = "O(1)";
	}
	else if (disorder < 0.2)
	{
		selection_sort(a, b, bench);
		bench->strategy_name = "adaptive (selection sort)";
		bench->strategy_complexity = "O(n^2)";
	}
	else if (disorder < 0.5)
	{
		chunk_sort(a, b, bench);
		bench->strategy_name = "adaptive (chunk sort)";
		bench->strategy_complexity = "O(n*sqrt(n))";
	}
	else
	{
		if (!radix_sort(a, b, bench))
			ft_putendl_fd("Error", 2);
		bench->strategy_name = "adaptive (radix sort)";
		bench->strategy_complexity = "O(n log n)";
	}
}

static int	run_fixed_strategy(char *strategy, t_stack **a, t_stack **b,
		t_bench *bench)
{
	if (is_strategy(strategy, "--simple"))
	{
		selection_sort(a, b, bench);
		bench->strategy_name = "simple (selection sort)";
		bench->strategy_complexity = "O(n^2)";
	}
	else if (is_strategy(strategy, "--medium"))
	{
		chunk_sort(a, b, bench);
		bench->strategy_name = "medium (chunk sort)";
		bench->strategy_complexity = "O(n*sqrt(n))";
	}
	else if (is_strategy(strategy, "--complex"))
	{
		if (!radix_sort(a, b, bench))
			ft_putendl_fd("Error", 2);
		bench->strategy_name = "complex (radix sort)";
		bench->strategy_complexity = "O(n log n)";
	}
	else
		return (0);
	return (1);
}

static void	execute_sorting(char *strategy, t_stack **a, t_bench *bench,
		double disorder)
{
	t_stack	*b;

	b = NULL;
	if (is_sorted(*a))
		return ;
	if (!run_fixed_strategy(strategy, a, &b, bench))
		sort_adaptive(a, &b, bench, disorder);
	clear_lst(&b);
}

int	main(int argc, char *argv[])
{
	static char		*strategies[5] = {"--simple", "--medium",
		"--complex", "--adaptive", NULL};
	t_flags_info	flag_info;
	t_stack			*a;
	t_bench			bench;
	double			disorder;

	a = NULL;
	if (argc == 1)
		return (0);
	flag_info = get_flag_info_and_check(argv, strategies);
	if (!check_numbers(argc, argv, flag_info.index_last_flag + 1))
		return (0);
	convert_args_to_stack(argc, argv, &a, flag_info.index_last_flag + 1);
	bench_init(&bench);
	disorder = compute_disorder(a);
	execute_sorting(flag_info.strategy_flag, &a, &bench, disorder);
	if (flag_info.has_bench_flag)
		print_bench(disorder, &bench);
	clear_lst(&a);
	return (0);
}
