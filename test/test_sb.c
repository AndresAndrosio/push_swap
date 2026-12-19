#include <assert.h>
#include <stdio.h>
#include "../ft_push_swap.h"

static void	print_success(const char *message)
{
	printf("\033[32mOK! %s\033[0m\n", message);
}

static void	add_value(t_stack **stack, int value, size_t index)
{
	ssize_t	added_index;

	added_index=add_node(stack, value);
	assert(added_index >= 0);
	assert((size_t)added_index == index);
}

static void	assert_stack(t_stack *stack, const int *values, size_t size)
{
	t_stack	*previous;
	size_t	index;

	previous=NULL;
	index=0;
	while(index < size)
	{
		assert(stack != NULL);
		assert(stack->value == values[index]);
		if(previous)
			assert(previous->next == stack);
		previous=stack;
		stack=stack->next;
		index++;
	}
	assert(stack == NULL);
	if(previous)
		assert(previous->next == NULL);
}

static void	free_stack(t_stack **stack)
{
	t_stack	*next;

	while(*stack)
	{
		next=(*stack)->next;
		free(*stack);
		*stack=next;
	}
}

static void	test_null_stack_pointer(void)
{
	t_bench		operation_amount;
	bench_init(&operation_amount);

	assert(sb(NULL, &operation_amount) == 0);
	print_success("sb safely rejects a null stack pointer.");
}

static void	test_empty_stack(void)
{
	t_stack	*stack;

	stack=NULL;
	t_bench		operation_amount;
	bench_init(&operation_amount);

	assert(sb(&stack, &operation_amount) == 0);
	assert(stack == NULL);
	print_success("sb leaves an empty stack unchanged.");
}

static void	test_single_node_stack(void)
{
	t_stack	*stack;
	int		values[] = {42};

	stack=NULL;
	add_value(&stack, 42, 0);
	t_bench		operation_amount;
	bench_init(&operation_amount);

	assert(sb(&stack, &operation_amount) == 0);
	assert_stack(stack, values, 1);
	free_stack(&stack);
	print_success("sb leaves a single-node stack unchanged.");
}

static void	test_two_node_stack(void)
{
	t_stack	*stack;
	int		values[] = {20, 10};

	stack=NULL;
	add_value(&stack, 10, 0);
	add_value(&stack, 20, 1);
	t_bench		operation_amount;
	bench_init(&operation_amount);

	assert(sb(&stack, &operation_amount) == 1);
	assert_stack(stack, values, 2);
	free_stack(&stack);
	print_success("sb swaps the first two nodes in a two-node stack.");
}

static void	test_multi_node_stack(void)
{
	t_stack	*stack;
	int		values[] = {20, 10, 30, 40};

	stack=NULL;
	add_value(&stack, 10, 0);
	add_value(&stack, 20, 1);
	add_value(&stack, 30, 2);
	add_value(&stack, 40, 3);
	t_bench		operation_amount;
	bench_init(&operation_amount);

	assert(sb(&stack, &operation_amount) == 1);
	assert_stack(stack, values, 4);
	free_stack(&stack);
	print_success("sb swaps the first two nodes and preserves the remaining links.");
}

static void	test_prints_operation(void)
{
	t_stack	*stack;
	char	output[8] = {0};
	t_bench		operation_amount;
	bench_init(&operation_amount);
	int		fds[2];
	int		saved_stdout;

	stack=NULL;
	add_value(&stack, 1, 0);
	add_value(&stack, 2, 1);
	fflush(stdout);
	saved_stdout = dup(1);
	assert(pipe(fds) == 0 && dup2(fds[1], 1) == 1);
	assert(sb(&stack, &operation_amount) == 1);
	dup2(saved_stdout, 1);
	close(fds[1]);
	assert(read(fds[0], output, sizeof(output) - 1) == 3);
	assert(ft_strncmp(output, "sb\n", 4) == 0);
	close(fds[0]);
	close(saved_stdout);
	free_stack(&stack);
	print_success("sb prints its operation.");
}

int	main(void)
{
	printf("Starting tests for sb...\n");
	test_null_stack_pointer();
	test_empty_stack();
	test_single_node_stack();
	test_two_node_stack();
	test_multi_node_stack();
	test_prints_operation();
	return 0;
}
