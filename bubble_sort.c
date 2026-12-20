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
 * One full bubble pass over A: size - 1 adjacent comparisons, left to
 * right, with no wrap-around (comparing the tail against the head
 * again would see the max against the min once almost sorted, and
 * swap them forever). The size - 1 rra calls undo the rotation so the
 * next pass starts from the same head again; the swaps they carried
 * stay, since rra only reverses position, not value.
 */
static int	bubble_pass(t_stack **a, int size, t_bench *bench)
{
	int	swapped;
	int	i;

	swapped = 0;
	i = 0;
	while (i < size - 1)
	{
		if ((*a)->value > (*a)->next->value)
		{
			sa(a, bench);
			swapped = 1;
		}
		ra(a, bench);
		i++;
	}
	while (i-- > 0)
		rra(a, bench);
	return (swapped);
}

/*
 * O(n) regime for low-disorder stacks (subject VI.3.3.4, disorder <
 * 0.2): with fewer than one inverted pair in five, very few elements
 * are displaced, so this converges in very few bubble passes.
 */
t_stack	*bubble_sort(t_stack **a, t_bench *bench)
{
	int	size;

	size = lstsize(*a);
	while (size > 1 && bubble_pass(a, size, bench))
		continue ;
	return (*a);
}
