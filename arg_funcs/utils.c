/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jcervera <jcervera@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 23:30:00 by jcervera          #+#    #+#             */
/*   Updated: 2026/12/05 23:30:00 by jcervera         ###   ########.fr       */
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

char	*next_num(char *str, char **begin_at)
{
	while (*str != '\0' && !ft_isdigit(*str) && *str != '+' && *str != '-')
		str++;
	if (*str == '\0')
		return (NULL);
	*begin_at = str;
	while (*str != ' ' && *str != '\0')
		str++;
	return (str);
}

int	find_num_in_argv(char *argv[], long num, int i_arg, int i_char)
{
	char	*str;
	char	*num_begin_at;
	char	*num_end_at;

	str = &argv[i_arg][i_char];
	while (argv[i_arg] != NULL)
	{
		num_end_at = next_num(str, &num_begin_at);
		while (num_end_at != NULL)
		{
			if (strtolong(num_begin_at, num_end_at) == num)
				return (1);
			num_end_at = next_num(num_end_at, &num_begin_at);
		}
		i_arg++;
		str = argv[i_arg];
	}
	return (0);
}

int	is_empty_arg(int argc, char *argv[])
{
	int	i_arg;
	int	i_char;

	i_arg = 1;
	while (i_arg < argc)
	{
		i_char = 0;
		while (argv[i_arg][i_char] != '\0')
		{
			if (argv[i_arg][i_char] != ' ')
				return (0);
			i_char++;
		}
		i_arg++;
	}
	return (1);
}
