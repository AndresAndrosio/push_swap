/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   add_node.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jcervera <jcervera@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 23:30:00 by jcervera          #+#    #+#             */
/*   Updated: 2026/12/05 23:30:00 by jcervera         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_push_swap.h"

ssize_t	add_node(t_stack **lst, int value)
{
	t_stack	*last_node;
	t_stack	*new_node;
	size_t	index;

	if (!lst)
		return (-1);
	new_node = ft_calloc(1, sizeof(t_stack));
	if (!new_node)
		return (-1);
	new_node->value = value;
	if (!*lst)
	{
		*lst = new_node;
		return (0);
	}
	last_node = *lst;
	index = 0;
	while (last_node->next)
	{
		last_node = last_node->next;
		index++;
	}
	new_node->before = last_node;
	last_node->next = new_node;
	return (index + 1);
}
