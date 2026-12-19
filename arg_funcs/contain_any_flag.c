#include "ft_push_swap.h"

int	contain_any_flag(char *argv[], char *flag_to_check)
{
	int	strategies_amount;
	int	strategies_i;
	int	argv_i;

	strategies_amount = sizeof(flag_to_check) / sizeof(*flag_to_check);
	if (argv == NULL || argv[1] == NULL)
		return (0);
	strategies_i = 0;
	while (strategies_i < strategies_amount)
	{
		while (argv[argv_i])
		{
			if (ft_strncmp(argv[argv_i], flag_to_check[strategies_i],
					ft_strlen(flag_to_check[strategies_i]) + 1) == 0)
				return (argv_i);
			strategies_i++;
			argv_i++;
		}
	}
	return (0);
}
