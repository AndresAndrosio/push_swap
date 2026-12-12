/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_small.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jcervera <jcervera@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 12:37:13 by jcervera          #+#    #+#             */
/*   Updated: 2026/12/05 23:05:22 by jcervera         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_push_swap.h"

int	is_sorted(t_stack *stack)
{
	while (stack != NULL && stack->next != NULL)
	{
		if (stack->value > stack->next->value)
			return (0);
		stack = stack->next;
	}
	return (1);
}

/**
 * Disorder is the share of pairs that are in the wrong order.
 * @return 1: disorder is below 20%, 0: otherwise
 */
int	is_mostly_sorted(t_stack *stack)
{
	t_stack	*next;
	long	inversions;
	long	pairs;

	inversions = 0;
	pairs = 0;
	while (stack != NULL)
	{
		next = stack->next;
		while (next != NULL)
		{
			inversions += (stack->value > next->value);
			pairs++;
			next = next->next;
		}
		stack = stack->next;
	}
	return (inversions * 5 < pairs);
}

static int	min_index(t_stack *stack)
{
	int	idx;
	int	min_idx;
	int	min_val;

	idx = 0;
	min_idx = 0;
	min_val = stack->value;
	while (stack != NULL)
	{
		if (stack->value < min_val)
		{
			min_val = stack->value;
			min_idx = idx;
		}
		stack = stack->next;
		idx++;
	}
	return (min_idx);
}

static void	sort_three(t_stack **a, int *op_amount)
{
	t_stack	*first;
	t_stack	*second;
	t_stack	*third;

	first = *a;
	second = first->next;
	third = second->next;
	if (first->value > second->value && first->value > third->value)
		ra(a, op_amount);
	else if (second->value > first->value && second->value > third->value)
		rra(a, op_amount);
	if ((*a)->value > (*a)->next->value)
		sa(a, op_amount);
}

t_stack	*sort_small(t_stack **a, t_stack **b, int *op_amount)
{
	t_rot_utils	utils;
	int			size;

	size = lstsize(*a);
	if (size == 2 && (*a)->value > (*a)->next->value)
		sa(a, op_amount);
	if (size <= 2)
		return (*a);
	utils.fwd = ra;
	utils.bwd = rra;
	utils.moves_amount = op_amount;
	while (size > 3)
	{
		move_to_top(a, min_index(*a), size, utils);
		pb(a, b, op_amount);
		size--;
	}
	sort_three(a, op_amount);
	while (*b != NULL)
		pa(a, b, op_amount);
	return (*a);
}
