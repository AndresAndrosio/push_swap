/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   contain_any_flag.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arozados <arozados@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 00:00:00 by arozados          #+#    #+#             */
/*   Updated: 2026/12/19 00:00:00 by arozados         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_push_swap.h"

int	contain_any_flag(char *argv[], char *flag_to_check[])
{
	int	argv_i;
	int	flag_i;

	if (argv == NULL || argv[1] == NULL)
		return (0);
	argv_i = 1;
	while (argv[argv_i])
	{
		flag_i = 0;
		while (flag_to_check[flag_i])
		{
			if (ft_strncmp(argv[argv_i], flag_to_check[flag_i],
					ft_strlen(flag_to_check[flag_i]) + 1) == 0)
				return (argv_i);
			flag_i++;
		}
		argv_i++;
	}
	return (0);
}
