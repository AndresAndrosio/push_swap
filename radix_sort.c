/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   radix_sort.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jcervera <jcervera@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 12:36:01 by jcervera          #+#    #+#             */
/*   Updated: 2026/12/05 23:05:16 by jcervera         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_push_swap.h"

static int	count_smaller(t_stack *stack, int value)
{
	int	count;

	count = 0;
	while (stack != NULL)
	{
		if (stack->value < value)
			count++;
		stack = stack->next;
	}
	return (count);
}

static int	normalize(t_stack *stack)
{
	int		*ranks;
	t_stack	*node;
	int		i;

	ranks = malloc(sizeof(int) * lstsize(stack));
	if (ranks == NULL)
		return (0);
	node = stack;
	i = 0;
	while (node != NULL)
	{
		ranks[i] = count_smaller(stack, node->value);
		node = node->next;
		i++;
	}
	node = stack;
	i = 0;
	while (node != NULL)
	{
		node->value = ranks[i];
		node = node->next;
		i++;
	}
	free(ranks);
	return (1);
}

static int	get_max_bits(int max)
{
	int	bits;

	bits = 0;
	while ((max >> bits) != 0)
		bits++;
	return (bits);
}

static void	radix_pass(t_stack **a, t_stack **b, int bit, int *op_amount)
{
	int	size;
	int	i;

	size = lstsize(*a);
	i = 0;
	while (i < size)
	{
		if ((((*a)->value >> bit) & 1) == 1)
			ra(a, op_amount);
		else
			pb(a, b, op_amount);
		i++;
	}
	while (*b != NULL)
		pa(a, b, op_amount);
}

t_stack	*radix_sort(t_stack **a, t_stack **b, int *op_amount)
{
	int	size;
	int	max_bits;
	int	bit;

	size = lstsize(*a);
	if (size < 2)
		return (*a);
	if (!normalize(*a))
		return (NULL);
	max_bits = get_max_bits(size - 1);
	bit = 0;
	while (bit < max_bits)
	{
		radix_pass(a, b, bit, op_amount);
		bit++;
	}
	return (*a);
}
