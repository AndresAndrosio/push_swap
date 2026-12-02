/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   a.c                                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arozados <arozados@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 11:24:51 by arozados          #+#    #+#             */
/*   Updated: 2026/12/02 11:24:52 by arozados         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../ft_push_swap.h"
int sa(t_stack **lst, int *operation_amount ){
    t_stack *first_ele;
    t_stack *second_ele;
    if(!lst || !*lst)
        return 0;
    first_ele=*lst;
    if(!first_ele->next || first_ele->before)
        return 0;
    second_ele=first_ele->next;
    first_ele->next=second_ele->next;
    if(first_ele->next)
        first_ele->next->before=first_ele;
    first_ele->before=second_ele;
    second_ele->before=NULL;
    second_ele->next=first_ele;
    *lst=second_ele;
    (*operation_amount)++;
    return 1;
}

int	pa(t_stack **a, t_stack **b,int *operation_amount)
{
	t_stack	*tmp;

	if (!b || !*b)
		return 0;
	tmp = *b;
	*b = (*b)->next;
	tmp->next = *a;
	*a = tmp;
    (*operation_amount)++;
	ft_putendl_fd("pa", 1);
    return 1;
}

int	ra(t_stack **a,int *operation_amount)
{
	t_stack	*first;
	t_stack	*last;

	if (!a || !*a || !(*a)->next)
		return 0;
	first = *a;
	*a = (*a)->next;
	last = *a;
	while (last->next)
		last = last->next;
	last->next = first;
	first->next = NULL;
    (*operation_amount)++;
	ft_putendl_fd("ra", 1);
    return 1;
}

int	rra(t_stack **a,int *operation_amount)
{
	t_stack	*cur;
	t_stack	*prev;

	if (!a || !*a || !(*a)->next)
		return 0;
	prev = NULL;
	cur = *a;
	while (cur->next)
	{
		prev = cur;
		cur = cur->next;
	}
	prev->next = NULL;
	cur->next = *a;
	*a = cur;
    (*operation_amount)++;
	ft_putendl_fd("rra", 1);
    return 1;
}
