/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checkers.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jcervera <jcervera@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 12:50:40 by jcervera          #+#    #+#             */
/*   Updated: 2026/12/05 23:05:03 by jcervera         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_push_swap.h"

int	contain_prohibit_char(int argc, const char *argv[])
{
	int	i_arg;
	int	i_char;

	i_arg = 1;
	while (i_arg < argc)
	{
		i_char = 0;
		while (argv[i_arg][i_char] != '\0')
		{
			if (argv[i_arg][i_char] != ' ' && !ft_isdigit(argv[i_arg][i_char])
				&& (argv[i_arg][i_char] != '+' && argv[i_arg][i_char] != '-'))
				return (1);
			i_char++;
		}
		i_arg++;
	}
	return (0);
}

static int	is_bad_char(char *c, unsigned int *signs, int *in_num, int *in_spc)
{
	if (*signs <= 1 && ft_isdigit(*c))
	{
		*signs = 0;
		*in_num = 1;
		*in_spc = 0;
	}
	if (*c == '+' || *c == '-')
	{
		(*signs)++;
		*in_spc = 0;
	}
	if (*c == ' ')
	{
		*in_spc = 1;
		*in_num = 0;
	}
	return (*signs > 1 || (*signs && *in_spc) || (*in_num && *signs > 0)
		|| (*signs == 1 && !ft_isdigit(c[1])));
}

char	*wrong_number_format(int argc, char *argv[])
{
	int				i_arg;
	int				i_char;
	int				in_spc;
	int				in_num;
	unsigned int	signs;

	i_arg = 1;
	while (i_arg < argc)
	{
		i_char = 0;
		signs = 0;
		in_num = 0;
		in_spc = 0;
		while (argv[i_arg][i_char] != '\0')
		{
			if (is_bad_char(&argv[i_arg][i_char], &signs, &in_num, &in_spc))
				return (argv[i_arg]);
			i_char++;
		}
		i_arg++;
	}
	return (NULL);
}

int	have_only_int_nums(int argc, char *argv[])
{
	int		i_arg;
	char	*num_begin_at;
	char	*num_end_at;
	long	num;

	i_arg = 1;
	while (i_arg < argc)
	{
		num_end_at = next_num(argv[i_arg], &num_begin_at);
		while (num_end_at != NULL)
		{
			num = strtolong(num_begin_at, num_end_at);
			if (num < INT_MIN || num > INT_MAX)
				return (0);
			num_end_at = next_num(num_end_at, &num_begin_at);
		}
		i_arg++;
	}
	return (1);
}

int	number_duplicated(int argc, char *argv[])
{
	int		i_arg;
	char	*num_begin_at;
	char	*num_end_at;
	long	num;

	i_arg = 1;
	while (i_arg < argc)
	{
		num_end_at = next_num(argv[i_arg], &num_begin_at);
		while (num_end_at != NULL)
		{
			num = strtolong(num_begin_at, num_end_at);
			if (find_num_in_argv(argv, num, i_arg,
					num_end_at - argv[i_arg]))
				return (1);
			num_end_at = next_num(num_end_at, &num_begin_at);
		}
		i_arg++;
	}
	return (0);
}
