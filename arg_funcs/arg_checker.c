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

t_flags_info	get_flag_info_and_check(char *argv[], char *strategies[])
{
	t_flags_info	flag_info;
	static char		*bench[1];
	int				strategy_position;
	int				bench_position;
	int				index_difference;

	bench[0] = "--bench";
	strategy_position = contain_any_flag(argv, strategies);
	bench_position = contain_any_flag(argv, bench);
	index_difference = strategy_position - bench_position;
	flag_info.has_bench_flag = bench_position;
	if (index_difference != 1 && index_difference != -1)
	{
		flag_info.strategy_flag = "--adaptive";
		flag_info.index_last_flag = 1;
		return (flag_info);
	}
	flag_info.strategy_flag = flag_info.strategy_flag;
	if (strategy_position > bench_position)
		flag_info.index_last_flag = strategy_position;
	else
		flag_info.index_last_flag = bench_position;
	return (flag_info);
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
