/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   only_int_nums.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arozados <arozados@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 02:14:39 by arozados         #+#    #+#             */
/*   Updated: 2026/12/11 03:44:08 by arozados        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_push_swap.h"

static int	is_number_start(char c)
{
	return (ft_isdigit(c) || c == '+' || c == '-');
}

static int	number_out_of_range(char *begin, char *end)
{
	long	num;

	num = strtolong(begin, end);
	return (num < INT_MIN || num > INT_MAX);
}

static int	arg_number_out_of_range(char *arg)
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
			if (number_out_of_range(begin, &arg[i + 1]))
				return (1);
			begin = NULL;
		}
		i++;
	}
	return (0);
}

int	have_only_int_nums(int argc, char *argv[], int start_at)
{
	int	i_arg;

	i_arg = start_at;
	while (i_arg < argc)
	{
		if (arg_number_out_of_range(argv[i_arg]))
			return (0);
		i_arg++;
	}
	return (1);
}
