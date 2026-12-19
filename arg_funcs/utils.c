/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arozados <arozados@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 01:38:54 by arozados         #+#    #+#             */
/*   Updated: 2026/12/11 03:05:37 by arozados        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_push_swap.h"

long	strtolong(char *begin_at, char *end_at)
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
	return (result * sign);
}

static int	is_number_start(char c)
{
	return (ft_isdigit(c) || c == '+' || c == '-');
}

static int	arg_contains_num(char *arg, long num, int i_char)
{
	char	*begin;
	long	num2;

	begin = NULL;
	while (arg[i_char] != '\0')
	{
		if (begin == NULL && is_number_start(arg[i_char]))
			begin = &arg[i_char];
		if (begin != NULL && (arg[i_char + 1] == ' '
				|| arg[i_char + 1] == '\0'))
		{
			num2 = strtolong(begin, &arg[i_char + 1]);
			if (num == num2)
				return (1);
			begin = NULL;
		}
		i_char++;
	}
	return (0);
}

int	find_num_in_argv(char *argv[], long num, int i_arg, int i_char)
{
	while (argv[i_arg] != NULL)
	{
		if (arg_contains_num(argv[i_arg], num, i_char))
			return (1);
		i_char = 0;
		i_arg++;
	}
	return (0);
}
