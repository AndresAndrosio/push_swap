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
	int		strategy;
	int		start;
	t_stack	*a;

	a = NULL;
	strategy = check_strategy(argc, argv);
	start = 1;
	if (strategy)
		start = 2;
	if (!check_numbers(argc, argv, start))
		return (0);
	convert_args_to_stack(argc, argv, &a, start);
	if (strategy)
		execute_sorting(argv[1], &a);
	else
		execute_sorting("--adaptive", &a);
	clear_lst(&a);
	return (0);
}
