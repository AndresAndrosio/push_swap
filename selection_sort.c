/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   selection_sort.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jcervera <jcervera@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/05 20:05:28 by jcervera          #+#    #+#             */
/*   Updated: 2026/12/05 12:50:03 by jcervera         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_push_swap.h"

static void	unload_b(t_stack **a, t_stack **b, t_rot_utils utils)
{
	int	size_b;

	size_b = lstsize(*b);
	if (size_b > 0)
	{
		utils.fwd = rb;
		utils.bwd = rrb;
		move_to_top(b, max_index(*b), size_b, utils);
	}
	while (*b)
		pa(a, b, utils.moves_amount);
}

t_stack	*selection_sort(t_stack **a, t_stack **b, int *operation_amount)
{
	int			size_a;
	int			size_b;
	t_move		best;
	t_rot_utils	utils;

	utils.moves_amount = operation_amount;
	while (*a)
	{
		size_a = lstsize(*a);
		size_b = lstsize(*b);
		best = find_best_move(*a, *b, size_a, size_b);
		utils.fwd = ra;
		utils.bwd = rra;
		move_to_top(a, best.idx_a, size_a, utils);
		utils.fwd = rb;
		utils.bwd = rrb;
		move_to_top(b, best.target_b, size_b, utils);
		pb(a, b, operation_amount);
	}
	unload_b(a, b, utils);
	return (*a);
}
