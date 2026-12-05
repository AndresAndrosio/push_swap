/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jcervera <jcervera@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 23:30:00 by jcervera          #+#    #+#             */
/*   Updated: 2026/12/05 23:30:00 by jcervera         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_push_swap.h"

/**
 * pass from str to int, str have to be checked its a int before of use it
 * @param begin_at: pointer of the begging number (a sign or number)
 * @param end_at: char pointer after the last number, its a space or a null byte
 * @return the number
 */
static int	strtoint(char *begin_at, char *end_at)
{
	long	result;
	int		sign;

	result = 0;
	sign = 1;
	if (*begin_at == '-')
		sign = -1;
	if (*begin_at == '-' || *begin_at == '+')
		begin_at++;
	while (begin_at != end_at)
	{
		result = result * 10 + (*begin_at - '0');
		begin_at++;
	}
	return ((int)(result * sign));
}

t_stack	**parser(int argc, char *argv[], t_stack **a)
{
	int		i_arg;
	char	*num_start_at;
	char	*num_end_at;

	i_arg = 1;
	while (i_arg < argc)
	{
		num_end_at = next_num(argv[i_arg], &num_start_at);
		while (num_end_at != NULL)
		{
			add_node(a, strtoint(num_start_at, num_end_at));
			num_end_at = next_num(num_end_at, &num_start_at);
		}
		i_arg++;
	}
	return (a);
}
