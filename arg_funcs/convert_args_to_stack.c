/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   convert_args_to_stack.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arozados <arozados@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 01:27:32 by arozados         #+#    #+#             */
/*   Updated: 2026/12/11 02:42:09 by arozados        ###   ########.fr       */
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

static int	is_number_start(char c)
{
	return (ft_isdigit(c) || c == '+' || c == '-');
}

static void	add_arg_numbers(char *arg, t_stack **a)
{
	int		i;
	char	*begin;

	i = 0;
	begin = NULL;
	while (arg[i] != '\0')
	{
		if (begin == NULL && is_number_start(arg[i]))
			begin = &arg[i];
		if (begin != NULL && (arg[i + 1] == ' ' || arg[i + 1] == '\0'))
		{
			add_node(a, strtoint(begin, &arg[i + 1]));
			begin = NULL;
		}
		i++;
	}
}

t_stack	**convert_args_to_stack(int argc, char *argv[], t_stack **a,
		int num_begin_at)
{
	int	i_arg;

	i_arg = num_begin_at;
	while (i_arg < argc)
	{
		add_arg_numbers(argv[i_arg], a);
		i_arg++;
	}
	return (a);
}
