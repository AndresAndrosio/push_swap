#include "../ft_push_swap.h"
#include <assert.h>
#include <stdio.h>

static void	print_success(const char *message)
{
	printf("\033[32mOK! %s\033[0m\n", message);
}

static void assert_conversion(int argc,char *argv[],int start,
	int expected[],size_t len)
{
	size_t i = 0;
	t_stack *nodes = NULL;
	t_stack *init_nodes;

	convert_args_to_stack(argc,argv,&nodes,start);
	init_nodes=nodes;
	while (i < len)
	{
		assert(nodes != NULL);
		assert(nodes->value == expected[i]);
		nodes=nodes->next;
		i++;
	}
	assert(nodes == NULL);
	clear_lst(&init_nodes);
}

static void assert_conversion_from_start(int argc,char *argv[],
	int expected[],size_t len)
{
	assert_conversion(argc,argv,1,expected,len);
}

static void assert_conversion_from(int argc,char *argv[],int start,
	int expected[],size_t len)
{
	assert_conversion(argc,argv,start,expected,len);
}

/* Argument conversion tests */

static void	test_multiple_arguments(void)
{
	char *argv[] = {
		"push_swap",
		"+1 -2 -3 +4",
		"         -6 -7 +8 -11      -20",
		NULL
	};
	int expected[] = {1, -2, -3, 4, -6, -7, 8, -11, -20};

	assert_conversion_from_start(3, argv, expected, 9);
	print_success("conversion handles multiple arguments.");
}

static void	test_leading_and_trailing_spaces(void)
{
	char *argv[] = {
		"push_swap",
		"      +1 -2 -3   +4       ",
		"         -6 -7 +8 -10      -11      ",
		NULL
	};
	int expected[] = {1, -2, -3, 4, -6, -7, 8, -10, -11};

	assert_conversion_from_start(3, argv, expected, 9);
	print_success("conversion handles leading and trailing spaces.");
}

static void	test_argument_with_only_spaces(void)
{
	char *argv[] = {
		"push_swap",
		"      +1 -2 -3   +4       ",
		"     ",
		"         -6 -7 +8 -10      -11      ",
		NULL
	};
	int expected[] = {1, -2, -3, 4, -6, -7, 8, -10, -11};

	assert_conversion_from_start(4, argv, expected, 9);
	print_success("conversion ignores arguments containing only spaces.");
}

static void	test_empty_argument(void)
{
	char *argv[] = {
		"push_swap",
		"      +1 -2 -3   +4       ",
		"",
		"         -6 -7 +8 -10      -11      ",
		NULL
	};
	int expected[] = {1, -2, -3, 4, -6, -7, 8, -10, -11};

	assert_conversion_from_start(4, argv, expected, 9);
	print_success("conversion ignores empty arguments.");
}

static void	test_numbers_without_positive_sign(void)
{
	char *argv[] = {
		"push_swap",
		"1 -2 -3   +4       ",
		"",
		"         -6 -7 +8 -10      -11      ",
		NULL
	};
	int expected[] = {1, -2, -3, 4, -6, -7, 8, -10, -11};

	assert_conversion_from_start(4, argv, expected, 9);
	print_success("conversion handles numbers without explicit positive signs.");
}

static void	test_negative_numbers(void)
{
	char *argv[] = {
		"push_swap",
		"-1 -2 -3   +4       ",
		"",
		"         -6 -7 +8 -10      -11      ",
		NULL
	};
	int expected[] = {-1, -2, -3, 4, -6, -7, 8, -10, -11};

	assert_conversion_from_start(4, argv, expected, 9);
	print_success("conversion handles negative numbers.");
}

static void	test_strategy_argument(void)
{
	char *argv[] = {"push_swap", "--simple", "1 -2", "3", NULL};
	int expected[] = {1, -2, 3};

	assert_conversion_from(4, argv, 2, expected, 3);
	print_success("conversion ignores the strategy argument.");
}

int	main(void)
{
	printf("Starting argument conversion tests...\n\n");

	test_multiple_arguments();
	test_leading_and_trailing_spaces();
	test_argument_with_only_spaces();
	test_empty_argument();
	test_numbers_without_positive_sign();
	test_negative_numbers();
	test_strategy_argument();

	printf("\nAll argument conversion tests passed!\n");
	return (0);
}
