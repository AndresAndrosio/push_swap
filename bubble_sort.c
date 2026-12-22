/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bubble_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arozados <arozados@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 00:00:00 by arozados          #+#    #+#             */
/*   Updated: 2026/12/20 00:00:00 by arozados         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_push_swap.h"

/*
 * A sorted cycle has exactly one descent, counting the last-to-first
 * edge. The element after that descent belongs at the top.
 */
static int	rotation_index(t_stack *a)
{
	int	first;
	int	index;
	int	i;

	first = a->value;
	index = 0;
	i = 1;
	while (a->next)
	{
		if (a->value > a->next->value)
		{
			if (index)
				return (-1);
			index = i;
		}
		a = a->next;
		i++;
	}
	if (index && a->value > first)
		return (-1);
	return (index);
}

/*
 * Each pass carries the prefix maximum forward, removing one larger
 * predecessor from every value that has one. Track the three largest
 * seen so far to reject inputs needing a third pass before any moves.
 */
static int	fits_two_passes(t_stack *a)
{
	int	largest[3];
	int	i;

	i = 0;
	while (i < 3)
		largest[i++] = INT_MIN;
	while (a)
	{
		if (a->value < largest[2])
			return (0);
		i = 2;
		while (i > 0 && a->value > largest[i - 1])
		{
			largest[i] = largest[i - 1];
			i--;
		}
		largest[i] = a->value;
		a = a->next;
	}
	return (1);
}

/* Complete one full turn without comparing the last and first values. */
static void	bubble_pass(t_stack **a, int size, t_bench *bench)
{
	while (size > 1)
	{
		if ((*a)->value > (*a)->next->value)
			sa(a, bench);
		ra(a, bench);
		size--;
	}
	ra(a, bench);
}

t_stack	*bubble_sort(t_stack **a, t_bench *bench)
{
	int	size;
	int	index;

	size = lstsize(*a);
	if (size < 2)
		return (*a);
	index = rotation_index(*a);
	if (index >= 0)
	{
		bench->strategy_name = "adaptive (rotation)";
		move_to_top(a, index, size, (t_rot_utils){ra, rra, bench});
	}
	else
	{
		if (!fits_two_passes(*a))
			return (NULL);
		bench->strategy_name = "adaptive (bubble sort)";
		bubble_pass(a, size, bench);
		if (!is_sorted(*a))
			bubble_pass(a, size, bench);
	}
	bench->strategy_complexity = "O(n)";
	return (*a);
}
