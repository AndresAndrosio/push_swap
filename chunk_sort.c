/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   chunk_sort.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arozados <arozados@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 00:00:00 by arozados          #+#    #+#             */
/*   Updated: 2026/12/20 00:00:00 by arozados         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_push_swap.h"

/* A value's rank is the number of smaller values in A. */
static void	assign_ranks(t_stack *a)
{
	t_stack	*node;
	t_stack	*other;

	node = a;
	while (node)
	{
		node->rank = 0;
		other = a;
		while (other)
		{
			if (other->value < node->value)
				node->rank++;
			other = other->next;
		}
		node = node->next;
	}
}

/* Sends A's current chunk to B's front (upper half) or back (lower). */
static void	push_until_bound(t_stack **a, t_stack **b, t_chunk_bounds bnd,
		t_bench *bench)
{
	int	visits;

	visits = *bnd.remaining;
	while (visits-- > 0)
	{
		if ((*a)->rank < bnd.end)
		{
			pb(a, b, bench);
			if ((*b)->rank < bnd.mid && (*b)->next)
				rb(b, bench);
			(*bnd.remaining)--;
		}
		else if (*bnd.remaining > 1)
			ra(a, bench);
	}
}

/* One pass over A per chunk: upper halves to B's front, lower to its back. */
static void	push_chunks(t_stack **a, t_stack **b, t_chunk_plan plan,
		t_bench *bench)
{
	t_chunk_bounds	bnd;
	int				end;
	int				remaining;
	int				i;

	end = 0;
	remaining = plan.size;
	bnd.remaining = &remaining;
	i = 0;
	while (i < plan.count)
	{
		bnd.mid = end + (plan.size / plan.count
				+ (i < plan.size % plan.count)) / 2;
		end += plan.size / plan.count + (i < plan.size % plan.count);
		bnd.end = end;
		push_until_bound(a, b, bnd, bench);
		i++;
	}
}

void	chunk_sort(t_stack **a, t_stack **b, t_bench *bench)
{
	t_stack	*node;
	int		size;
	int		q;
	int		i;

	node = *a;
	while (node && node->next && node->value < node->next->value)
		node = node->next;
	if (!node || !node->next)
		return ;
	size = lstsize(*a);
	q = 1;
	while (q + 1 <= size / (q + 1))
		q++;
	assign_ranks(*a);
	push_chunks(a, b, (t_chunk_plan){size, q}, bench);
	i = q;
	while (i-- > 0)
		unload_chunk(a, b, (t_chunk){size / q + (i < size % q), i}, bench);
}
