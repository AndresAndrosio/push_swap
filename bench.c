/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arozados <arozados@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 00:00:00 by arozados          #+#    #+#             */
/*   Updated: 2026/12/19 00:00:00 by arozados         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_push_swap.h"

/*
 * Disorder index as defined by the subject (VI.3.2): share of pairs
 * (i, j) with i before j where a[i] > a[j], over every possible pair.
 * Must be computed before any sorting move is applied.
 */
double	compute_disorder(t_stack *a)
{
	t_stack	*i;
	t_stack	*j;
	long	mistakes;
	long	total_pairs;

	mistakes = 0;
	total_pairs = 0;
	i = a;
	while (i)
	{
		j = i->next;
		while (j)
		{
			total_pairs++;
			if (i->value > j->value)
				mistakes++;
			j = j->next;
		}
		i = i->next;
	}
	if (total_pairs == 0)
		return (0.0);
	return ((double)mistakes / (double)total_pairs);
}

void	bench_init(t_bench *bench)
{
	bench->sa = 0;
	bench->sb = 0;
	bench->ss = 0;
	bench->pa = 0;
	bench->pb = 0;
	bench->ra = 0;
	bench->rb = 0;
	bench->rr = 0;
	bench->rra = 0;
	bench->rrb = 0;
	bench->rrr = 0;
	bench->total = 0;
	bench->strategy_name = "none";
	bench->strategy_complexity = "O(1)";
}

/* Prints `ratio` (0..1) as a percentage with exactly two decimals. */
static void	print_percent(double ratio)
{
	long	basis_points;

	basis_points = (long)(ratio * 10000.0 + 0.5);
	if (basis_points < 0)
		basis_points = 0;
	if (basis_points > 10000)
		basis_points = 10000;
	ft_putnbr_fd((int)(basis_points / 100), 2);
	ft_putchar_fd('.', 2);
	if (basis_points % 100 < 10)
		ft_putchar_fd('0', 2);
	ft_putnbr_fd((int)(basis_points % 100), 2);
	ft_putchar_fd('%', 2);
}

static void	print_op_count(char *op_name, int count)
{
	ft_putstr_fd("[bench] ", 2);
	ft_putstr_fd(op_name, 2);
	ft_putstr_fd(": ", 2);
	ft_putnbr_fd(count, 2);
	ft_putchar_fd('\n', 2);
}

/*
 * Benchmark report required by the subject (VI.5): disorder index,
 * strategy name and theoretical complexity, total operations and the
 * count for each operation type. Always written to stderr.
 */
void	print_bench(double disorder, t_bench *bench)
{
	ft_putstr_fd("[bench] disorder index: ", 2);
	print_percent(disorder);
	ft_putchar_fd('\n', 2);
	ft_putstr_fd("[bench] strategy: ", 2);
	ft_putstr_fd(bench->strategy_name, 2);
	ft_putstr_fd(" - ", 2);
	ft_putstr_fd(bench->strategy_complexity, 2);
	ft_putchar_fd('\n', 2);
	ft_putstr_fd("[bench] total operations: ", 2);
	ft_putnbr_fd(bench->total, 2);
	ft_putchar_fd('\n', 2);
	print_op_count("sa", bench->sa);
	print_op_count("sb", bench->sb);
	print_op_count("ss", bench->ss);
	print_op_count("pa", bench->pa);
	print_op_count("pb", bench->pb);
	print_op_count("ra", bench->ra);
	print_op_count("rb", bench->rb);
	print_op_count("rr", bench->rr);
	print_op_count("rra", bench->rra);
	print_op_count("rrb", bench->rrb);
	print_op_count("rrr", bench->rrr);
}
