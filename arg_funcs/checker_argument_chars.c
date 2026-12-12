/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_argument_chars.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arozados <arozados@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 01:16:48 by arozados         #+#    #+#             */
/*   Updated: 2026/12/11 02:29:17 by arozados        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_push_swap.h"

static int	is_prohibited(char c)
{
	return (c != ' ' && !ft_isdigit(c) && c != '+' && c != '-');
}

int	contain_prohibit_char(int argc, const char *argv[], int num_begin_at)
{
	int	i_arg;
	int	i_char;

	i_arg = num_begin_at;
	i_char = 0;
	while (i_arg < argc)
	{
		while (argv[i_arg][i_char] != '\0')
		{
			if (is_prohibited(argv[i_arg][i_char]))
				return (1);
			i_char++;
		}
		i_char = 0;
		i_arg++;
	}
	return (0);
}

int	is_empty_arg(int argc, char *argv[], int num_begin_at)
{
	int	i_arg;
	int	i_char;

	i_arg = num_begin_at;
	i_char = 0;
	while (i_arg < argc)
	{
		while (argv[i_arg][i_char] != '\0')
		{
			if (argv[i_arg][i_char] != ' ')
				return (0);
			i_char++;
		}
		i_char = 0;
		i_arg++;
	}
	return (1);
}
