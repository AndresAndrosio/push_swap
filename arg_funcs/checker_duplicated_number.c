/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_duplicated_number.c                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arozados <arozados@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 01:51:11 by arozados         #+#    #+#             */
/*   Updated: 2026/12/11 03:18:26 by arozados        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_push_swap.h"

static int	is_number_start(char c)
{
	return (ft_isdigit(c) || c == '+' || c == '-');
}

static int	arg_has_duplicate(char *arg, char *argv[], int i_arg, int i_char)
{
	char	*begin;
	long	num;

	begin = NULL;
	while (arg[i_char] != '\0')
	{
		if (begin == NULL && is_number_start(arg[i_char]))
			begin = &arg[i_char];
		if (begin != NULL && (arg[i_char + 1] == ' '
				|| arg[i_char + 1] == '\0'))
		{
			num = strtolong(begin, &arg[i_char + 1]);
			if (find_num_in_argv(argv, num, i_arg, i_char + 1))
				return (1);
			begin = NULL;
		}
		i_char++;
	}
	return (0);
}

int	number_duplicated(int argc, char *argv[], int start_at)
{
	int	i_arg;

	i_arg = start_at;
	while (i_arg < argc)
	{
		if (arg_has_duplicate(argv[i_arg], argv, i_arg, 0))
			return (1);
		i_arg++;
	}
	return (0);
}
