/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_push_swap.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jcervera <jcervera@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/05 21:11:24 by jcervera          #+#    #+#             */
/*   Updated: 2026/12/05 23:05:08 by jcervera         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_push_swap.h"

int	main(int argc, char *argv[])
{
	t_stack	*a;
	t_stack	*b;
	int		op_amount;

	if (argc < 2)
		return (0);
	if (!check_arg(argc, argv))
		return (1);
	a = NULL;
	b = NULL;
	op_amount = 0;
	parser(argc, argv, &a);
	if (!is_sorted(a))
	{
		if (lstsize(a) <= 5)
			sort_small(&a, &b, &op_amount);
		else if (radix_sort(&a, &b, &op_amount) == NULL)
			ft_putendl_fd("Error", 2);
	}
	clear_lst(&a);
	clear_lst(&b);
	return (0);
}
