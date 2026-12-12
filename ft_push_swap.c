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

static void	execute_sorting(char *strategy, t_stack **a)
{
	t_stack	*b;
	int		operation_amount;

	b = NULL;
	operation_amount = 0;
	if (ft_strncmp(strategy, "--simple", ft_strlen("--simple") + 1) == 0)
		selection_sort(a, &b, &operation_amount);
	if (ft_strncmp(strategy, "--medium", ft_strlen("--medium") + 1) == 0)
		write(1, "medium execution", ft_strlen("medium execution"));
	if (ft_strncmp(strategy, "--complex", ft_strlen("--complex") + 1) == 0)
		write(1, "complex execution", ft_strlen("complex execution"));
	if (ft_strncmp(strategy, "--adaptive", ft_strlen("--adaptive") + 1) == 0)
		write(1, "complex adaptive", ft_strlen("complex adaptive"));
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
	return (0);
}
