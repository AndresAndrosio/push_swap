/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b.c                                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arozados <arozados@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 11:24:44 by arozados          #+#    #+#             */
/*   Updated: 2026/12/02 11:24:44 by arozados         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../ft_push_swap.h"

int sb(t_stack **lst, int *operation_amount)
{
    t_stack *first_ele;
    t_stack *second_ele;

    if (!lst || !*lst)
        return 0;
    first_ele = *lst;
    if (!first_ele->next || first_ele->before)
        return 0;
    second_ele = first_ele->next;
    first_ele->next = second_ele->next;
    if (first_ele->next)
        first_ele->next->before = first_ele;
    first_ele->before = second_ele;
    second_ele->before = NULL;
    second_ele->next = first_ele;
    *lst = second_ele;
    (*operation_amount)++;
    return 1;
}

/**
 * First element of A goes to the first position of B.
 */
int 	pb(t_stack **a, t_stack **b,int *operation_amount)
{
	t_stack	*tmp;

	if (!a || !*a)
		return 0;
	tmp = *a;
	*a = (*a)->next;
	tmp->next = *b;
	*b = tmp;
    (*operation_amount)++;
	ft_putendl_fd("pb", 1);
    return 1;
}

/**
 * The first element goes to the last position.
 */
int	rb(t_stack **b,int *operation_amount)
{
	t_stack	*first;
	t_stack	*last;

	if (!b || !*b || !(*b)->next)
		return 0;
	first = *b;
	*b = (*b)->next;
	last = *b;
	while (last->next)
		last = last->next;
	last->next = first;
	first->next = NULL;
    (*operation_amount)++;
	ft_putendl_fd("rb", 1);
    return 1;
}

int	rrb(t_stack **b, int *operation_amount )
{
	t_stack	*cur;
	t_stack	*prev;

	if (!b || !*b || !(*b)->next)
		return 0;
	prev = NULL;
	cur = *b;
	while (cur->next)
	{
		prev = cur;
		cur = cur->next;
	}
	prev->next = NULL;
	cur->next = *b;
	*b = cur;
    (*operation_amount)++;
	ft_putendl_fd("rrb", 1);
    return 1;
}