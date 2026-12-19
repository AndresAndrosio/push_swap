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
static void	unload_half(t_stack **a, t_stack **b, int size, int *moves)
{
	int	depth;
	int	i;

	while (size > 0)
	{
		depth = prefix_max_depth(*b, size);
		i = depth;
		while (i-- > 0)
			rb(b, moves);
		pa(a, b, moves);
		if (*b && (*b)->next)
			while (depth-- > 0)
				rrb(b, moves);
		size--;
	}
}

void	unload_chunk(t_stack **a, t_stack **b, int size, int index,
		int *moves)
{
	int	lower;
	int	len;

	lower = size / 2;
	unload_half(a, b, size - lower, moves);
	/* B is U[index-1] ... U[0] L[0] ... L[index] at this point. */
	if (index > 0 && lower > 0)
	{
		/* Earlier chunks make the reverse path strictly shorter. */
		len = lstsize(*b);
		move_to_top(b, len - lower, len, (t_rot_utils){rb, rrb, moves});
	}
	unload_half(a, b, lower, moves);
}
