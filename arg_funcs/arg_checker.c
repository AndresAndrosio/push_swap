/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   arg_checker.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arozados <arozados@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 01:07:23 by arozados         #+#    #+#             */
/*   Updated: 2026/12/11 02:13:51 by arozados        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_push_swap.h"

int	check_strategy(int argc, char *argv[])
{
	static char	*strategies[] = {
		"--simple", "--medium", "--complex", "--adaptive"
	};
	int			i;

	if (argc < 2 || argv == NULL || argv[1] == NULL)
		return (0);
	i = 0;
	while (i < 4)
	{
		if (ft_strncmp(argv[1], strategies[i],
				ft_strlen(strategies[i]) + 1) == 0)
			return (1);
		i++;
	}
	return (0);
}

int	check_numbers(int argc, char *argv[], int num_begin_at)
{
	if (argc <= num_begin_at || is_empty_arg(argc, argv, num_begin_at)
		|| contain_prohibit_char(argc, (const char **)argv, num_begin_at)
		|| wrong_number_format(argc, argv, num_begin_at) != NULL
		|| !have_only_int_nums(argc, argv, num_begin_at)
		|| number_duplicated(argc, argv, num_begin_at))
	{
		ft_putendl_fd("Error", 2);
		return (0);
	}
	return (1);
}
