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

/* One pass over A per chunk: upper halves to B's front, lower to its back. */
static void	push_chunks(t_stack **a, t_stack **b, int size, int count,
		int *moves)
{
	int	i;
	int	end;
	int	mid;
	int	remaining;
	int	visits;

	end = 0;
	remaining = size;
	i = 0;
	while (i < count)
	{
		mid = end + (size / count + (i < size % count)) / 2;
		end += size / count + (i < size % count);
		visits = remaining;
		while (visits-- > 0)
		{
			if ((*a)->rank < end)
			{
				pb(a, b, moves);
				if ((*b)->rank < mid && (*b)->next)
					rb(b, moves);
				remaining--;
			}
			else if (remaining > 1)
				ra(a, moves);
		}
		i++;
	}
}

void	chunk_sort(t_stack **a, t_stack **b, int *operation_amount)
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
	push_chunks(a, b, size, q, operation_amount);
	i = q;
	while (i-- > 0)
		unload_chunk(a, b, size / q + (i < size % q), i, operation_amount);
}
