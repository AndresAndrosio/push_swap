/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_format_number.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arozados <arozados@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 02:03:47 by arozados         #+#    #+#             */
/*   Updated: 2026/12/11 03:31:52 by arozados        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_push_swap.h"

static int	invalid_format(unsigned int sign_amount, int in_space,
		int in_number, char next)
{
	return (sign_amount > 1 || (sign_amount && in_space) || (in_number
			&& sign_amount > 0) || (sign_amount == 1 && !ft_isalnum(next)));
}

static void	update_format_state(char c, unsigned int *sign, int *space,
		int *number)
{
	if (*sign <= 1 && ft_isdigit(c))
	{
		*sign = 0;
		*number = 1;
		*space = 0;
	}
	if (c == '+' || c == '-')
	{
		(*sign)++;
		*space = 0;
	}
	if (c == ' ')
	{
		*space = 1;
		*number = 0;
	}
}

static int	arg_format_is_invalid(char *arg, unsigned int *sign, int *space,
		int *number)
{
	int	i;

	i = 0;
	while (arg[i] != '\0')
	{
		update_format_state(arg[i], sign, space, number);
		if (invalid_format(*sign, *space, *number, arg[i + 1]))
			return (1);
		i++;
	}
	return (0);
}

char	*wrong_number_format(int argc, char *argv[], int num_begin_at)
{
	int				i_arg;
	int				in_space;
	int				in_number;
	unsigned int	sign_amount;

	i_arg = num_begin_at;
	sign_amount = 0;
	in_space = 0;
	in_number = 0;
	while (i_arg < argc)
	{
		if (arg_format_is_invalid(argv[i_arg], &sign_amount, &in_space,
				&in_number))
			return (argv[i_arg]);
		i_arg++;
	}
	return (NULL);
}
