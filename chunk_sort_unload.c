/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   chunk_sort_unload.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arozados <arozados@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 00:00:00 by arozados          #+#    #+#             */
/*   Updated: 2026/12/20 00:00:00 by arozados         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_push_swap.h"

static int	prefix_max_depth(t_stack *node, int size)
{
	int	max;
	int	depth;
	int	i;

	max = node->rank;
	depth = 0;
	i = 0;
	while (++i < size)
	{
		node = node->next;
		if (node->rank > max)
		{
			max = node->rank;
			depth = i;
		}
	}
	return (depth);
}

/* Undo the rotations after each pa to keep the surviving half in front. */
static void	unload_half(t_stack **a, t_stack **b, int size, t_bench *bench)
{
	int	depth;
	int	i;

	while (size > 0)
	{
		depth = prefix_max_depth(*b, size);
		i = depth;
		while (i-- > 0)
			rb(b, bench);
		pa(a, b, bench);
		if (*b && (*b)->next)
			while (depth-- > 0)
				rrb(b, bench);
		size--;
	}
}

/*
 * At this point B holds U[index-1] ... U[0] L[0] ... L[index]: earlier
 * chunks make the reverse path to the lower half strictly shorter.
 */
void	unload_chunk(t_stack **a, t_stack **b, t_chunk chunk, t_bench *bench)
{
	int	lower;
	int	len;

	lower = chunk.size / 2;
	unload_half(a, b, chunk.size - lower, bench);
	if (chunk.index > 0 && lower > 0)
	{
		len = lstsize(*b);
		move_to_top(b, len - lower, len, (t_rot_utils){rb, rrb, bench});
	}
	unload_half(a, b, lower, bench);
}
