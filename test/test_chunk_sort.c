#define _POSIX_C_SOURCE 200809L
#include "../ft_push_swap.h"
#include <assert.h>
#include <errno.h>
#include <limits.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

#define MEDIUM_MAX_VALUES 500
#define CLI_TIMEOUT_SECONDS 10
#define INT_ARG_BYTES 32

static void	assert_values(t_stack *a, const int *expected, int size)
{
	for (int i = 0; i < size; i++)
	{
		assert(a != NULL);
		assert(a->value == expected[i]);
		a = a->next;
	}
	assert(a == NULL);
}

static long long	move_cap(int size)
{
	int			q;
	int			chunk;
	long long	lower;
	long long	upper;
	long long	cap;

	if (size == 0)
		return (0);
	q = 1;
	while ((q + 1LL) * (q + 1LL) <= size)
		q++;
	cap = size;
	for (int i = 0; i < q; i++)
	{
		chunk = size / q + (i < size % q);
		lower = chunk / 2;
		upper = chunk - lower;
		/* Earlier A passes, B placement and promotion, then extraction. */
		cap += (long long)i * chunk + 2 * lower + lower * lower + upper * upper;
	}
	return (cap);
}

static void	check_sort(const int *input, const int *expected, int size,
		int expect_moves)
{
	t_stack	*a = NULL;
	t_stack	*b = NULL;
	int		moves = 0;

	for (int i = 0; i < size; i++)
		assert(add_node(&a, input[i]) >= 0);
	assert_values(a, input, size);
	chunk_sort(&a, &b, &moves);
	assert(b == NULL);
	assert((moves > 0) == expect_moves);
	assert(moves <= move_cap(size));
	assert_values(a, expected, size);
	clear_lst(&a);
}

/* Replay A and check each lower-half placement in the emitted loading trace. */
static int	assert_balanced_pushes(FILE *trace, const int *input)
{
	int	queue[7];
	int	remaining = 7;
	int	commands = 0;
	int	top;
	int	end;
	int	mid;
	char	line[8];

	memcpy(queue, input, sizeof(queue));
	while (remaining > 0)
	{
		assert(fgets(line, sizeof(line), trace));
		commands++;
		/* floor(sqrt(7)) = 2: [0,2)/[2,4), then [4,5)/[5,7). */
		end = 7 - remaining < 4 ? 4 : 7;
		mid = end == 4 ? 2 : 5;
		top = queue[0];
		memmove(queue, queue + 1, (remaining - 1) * sizeof(*queue));
		if (!strcmp(line, "pb\n"))
		{
			assert(top < end);
			remaining--;
			if (top < mid && remaining < 6)
			{
				assert(fgets(line, sizeof(line), trace));
				assert(!strcmp(line, "rb\n"));
				commands++;
			}
		}
		else
		{
			assert(!strcmp(line, "ra\n") && remaining > 1 && top >= end);
			queue[remaining - 1] = top;
		}
	}
	/* This fixture leaves rank 6 on top, so unloading starts with pa. */
	assert(fgets(line, sizeof(line), trace) && !strcmp(line, "pa\n"));
	commands++;
	while (fgets(line, sizeof(line), trace))
	{
		assert(!strcmp(line, "rb\n") || !strcmp(line, "rrb\n")
			|| !strcmp(line, "pa\n"));
		commands++;
	}
	assert(!ferror(trace));
	return (commands);
}

static void	test_balanced_pushes(void)
{
	t_stack	*a = NULL;
	t_stack	*b = NULL;
	int		input[] = {5, 1, 6, 0, 3, 4, 2};
	int		moves = 0;
	int		stdout_fd;
	FILE	*trace = tmpfile();

	assert(trace != NULL);
	for (int i = 0; i < 7; i++)
		assert(add_node(&a, input[i]) == i);
	assert(fflush(stdout) == 0);
	stdout_fd = dup(STDOUT_FILENO);
	assert(stdout_fd >= 0 && dup2(fileno(trace), STDOUT_FILENO) >= 0);
	chunk_sort(&a, &b, &moves);
	assert(fflush(stdout) == 0);
	assert(dup2(stdout_fd, STDOUT_FILENO) >= 0 && close(stdout_fd) == 0);
	rewind(trace);
	assert(assert_balanced_pushes(trace, input) == moves);
	assert(fclose(trace) == 0);
	assert(moves <= move_cap(7) && b == NULL);
	assert_values(a, (int []){0, 1, 2, 3, 4, 5, 6}, 7);
	clear_lst(&a);
	puts("OK! chunk_sort places both chunk halves as expected.");
}

static void	test_small_inputs(void)
{
	const int	sorted[] = {INT_MIN, -91, 0, 3, 29, 100, INT_MAX};
	const int	mixed[] = {100, INT_MAX, -91, 29, 0, INT_MIN, 3};
	const int	reverse[] = {INT_MAX, 100, 29, 3, 0, -91, INT_MIN};
	const int	pair[] = {-91, INT_MIN};

	check_sort(NULL, NULL, 0, 0);
	check_sort(sorted, sorted, 1, 0);
	check_sort(sorted, sorted, 7, 0);
	check_sort(pair, sorted, 2, 1);
	check_sort(mixed, sorted, 7, 1);
	check_sort(reverse, sorted, 7, 1);
	puts("OK! chunk_sort handles small inputs and signed extremes.");
}

static void	test_near_square(void)
{
	const int	sizes[] = {8, 9, 10, 15, 16, 17};
	int	input[17];
	int	expected[17];

	for (size_t j = 0; j < sizeof(sizes) / sizeof(*sizes); j++)
	{
		for (int i = 0; i < sizes[j]; i++)
		{
			input[i] = ((7 * i + 2) % sizes[j]) * 11 - 70;
			expected[i] = i * 11 - 70;
		}
		check_sort(input, expected, sizes[j], 1);
	}
	puts("OK! chunk_sort handles sizes around perfect squares.");
}

static void	test_reverse(void)
{
	int	input[101];
	int	expected[101];
	int	i;

	for (i = 0; i < 101; i++)
	{
		input[i] = 100 - i;
		expected[i] = i;
	}
	check_sort(input, expected, 101, 1);
	puts("OK! chunk_sort sorts 101 descending values within its move cap.");
}

static void	test_move_caps(void)
{
	assert(move_cap(100) == 1150 && move_cap(100) < 2000);
	assert(move_cap(500) == 11878 && move_cap(500) < 12000);
	puts("OK! chunk_sort's theoretical move caps are below both limits.");
}

static void	test_chunk_sort_unit(void)
{
	printf("Starting tests for chunk_sort...\n");
	test_move_caps();
	test_small_inputs();
	test_near_square();
	test_reverse();
	test_balanced_pushes();
}

/* Independent replay of instructions emitted by the real CLI. */
typedef struct s_replay_stack
{
	int	values[MEDIUM_MAX_VALUES];
	int	size;
} t_replay_stack;

enum e_action {SWAP, ROTATE, REVERSE, PUSH};
enum e_target {A = 1, B = 2, BOTH = A | B};

static int	change_stack(t_replay_stack *stack, enum e_action action)
{
	int	*v = stack->values;
	int	last = stack->size - 1;
	int	saved;

	if (last < 1)
		return (0);
	saved = v[0];
	if (action == SWAP)
	{
		v[0] = v[1];
		v[1] = saved;
	}
	else if (action == ROTATE)
	{
		memmove(v, v + 1, last * sizeof(*v));
		v[last] = saved;
	}
	else
	{
		saved = v[last];
		memmove(v + 1, v, last * sizeof(*v));
		v[0] = saved;
	}
	return (1);
}

/* Return -1 for an unknown opcode, 0 for a no-op, or 1 for a move. */
static int	apply_opcode(t_replay_stack stacks[2], const char *opcode)
{
	static const struct {
		const char		*name;
		enum e_action	action;
		enum e_target	target;
	} ops[] = {
		{"sa", SWAP, A}, {"sb", SWAP, B}, {"ss", SWAP, BOTH},
		{"ra", ROTATE, A}, {"rb", ROTATE, B}, {"rr", ROTATE, BOTH},
		{"rra", REVERSE, A}, {"rrb", REVERSE, B}, {"rrr", REVERSE, BOTH},
		{"pa", PUSH, A}, {"pb", PUSH, B}
	};
	t_replay_stack	*src;
	t_replay_stack	*dst;
	int				changed;

	for (size_t i = 0; i < sizeof(ops) / sizeof(*ops); i++)
	{
		if (strcmp(ops[i].name, opcode) != 0)
			continue ;
		if (ops[i].action == PUSH)
		{
			dst = &stacks[ops[i].target == B];
			src = &stacks[ops[i].target == A];
			if (src->size == 0)
				return (0);
			memmove(dst->values + 1, dst->values, dst->size * sizeof(int));
			dst->values[0] = src->values[0];
			dst->size++;
			src->size--;
			memmove(src->values, src->values + 1, src->size * sizeof(int));
			return (1);
		}
		changed = 0;
		if (ops[i].target & A)
			changed |= change_stack(&stacks[0], ops[i].action);
		if (ops[i].target & B)
			changed |= change_stack(&stacks[1], ops[i].action);
		return (changed);
	}
	return (-1);
}

static int	compare_ints(const void *left, const void *right)
{
	int	a = *(const int *)left;
	int	b = *(const int *)right;

	return ((a > b) - (a < b));
}

/* Consume exactly one LF-terminated instruction, or a clean EOF. */
static int	read_opcode(FILE *output, char opcode[4])
{
	int	ch;
	int	len = 0;

	while ((ch = fgetc(output)) != EOF && ch != '\n')
	{
		if (len == 3 || ch < 'a' || ch > 'z')
			return (-1);
		opcode[len++] = (char)ch;
	}
	if (ch == EOF)
		return (len != 0 || ferror(output) ? -1 : 0);
	opcode[len] = '\0';
	return (1);
}

static int	replay_medium(FILE *output, const int *values, int size)
{
	t_replay_stack	stacks[2];
	int				expected[MEDIUM_MAX_VALUES];
	int				count = 0;
	int				result;
	char			opcode[4];

	stacks[0].size = size;
	stacks[1].size = 0;
	memcpy(stacks[0].values, values, size * sizeof(int));
	memcpy(expected, values, size * sizeof(int));
	qsort(expected, size, sizeof(int), compare_ints);
	while ((result = read_opcode(output, opcode)) > 0)
	{
		result = apply_opcode(stacks, opcode);
		if (count == INT_MAX)
		{
			fputs("too many moves\n", stderr);
			return (-1);
		}
		if (result <= 0)
		{
			fprintf(stderr, "line %d: %s opcode '%s'\n", count + 1,
				result == 0 ? "no-op" : "unknown or malformed", opcode);
			return (-1);
		}
		count++;
	}
	if (result < 0)
		fprintf(stderr, "malformed or unreadable instruction after %d moves\n", count);
	else if (stacks[1].size != 0 || stacks[0].size != size
		|| memcmp(stacks[0].values, expected, size * sizeof(int)))
		fprintf(stderr, "after %d moves: A is not sorted input or B is not empty\n", count);
	else
		return (count);
	return (-1);
}

static void	build_argv(char **argv, char *args, const int *values,
		int size, int quoted)
{
	int	len;

	argv[0] = "../push_swap";
	argv[1] = "--medium";
	argv[2] = args;
	for (int i = 0; i < size; i++)
	{
		if (!quoted)
			argv[i + 2] = args;
		len = snprintf(args, INT_ARG_BYTES, "%d", values[i]);
		assert(len > 0 && len < INT_ARG_BYTES);
		args += len;
		if (quoted && i + 1 < size)
			*args = ' ';
		args++;
	}
	argv[quoted ? 3 : size + 2] = NULL;
}

static void	exec_medium(char **argv, int output_fd, int error_fd)
{
	if (dup2(error_fd, STDERR_FILENO) == -1
		|| dup2(output_fd, STDOUT_FILENO) == -1)
	{
		perror("dup2");
		_exit(126);
	}
	if (output_fd > STDERR_FILENO)
		close(output_fd);
	if (error_fd > STDERR_FILENO)
		close(error_fd);
	execv(argv[0], argv);
	perror(argv[0]);
	_exit(127);
}

static int	wait_for_medium(pid_t pid, int *status)
{
	const struct timespec	pause = {0, 1000000};
	struct timespec			deadline;
	struct timespec			now;
	pid_t					result;

	if (clock_gettime(CLOCK_MONOTONIC, &deadline) == 0)
	{
		deadline.tv_sec += CLI_TIMEOUT_SECONDS;
		while (1)
		{
			result = waitpid(pid, status, WNOHANG);
			if (result == pid)
				return (0);
			if (result < 0 && errno != EINTR)
			{
				perror("waitpid");
				return (-1);
			}
			if (clock_gettime(CLOCK_MONOTONIC, &now) == -1)
			{
				perror("clock_gettime");
				break ;
			}
			if (now.tv_sec > deadline.tv_sec || (now.tv_sec == deadline.tv_sec
					&& now.tv_nsec >= deadline.tv_nsec))
			{
				fprintf(stderr, "push_swap timed out after %d seconds\n",
					CLI_TIMEOUT_SECONDS);
				break ;
			}
			nanosleep(&pause, NULL);
		}
	}
	else
		perror("clock_gettime");
	kill(pid, SIGKILL);
	while (waitpid(pid, status, 0) < 0 && errno == EINTR)
		;
	return (-1);
}

static int	check_exit(int status, FILE *errors)
{
	char	buffer[512];
	size_t	used;

	rewind(errors);
	used = fread(buffer, 1, sizeof(buffer), errors);
	if (WIFEXITED(status) && WEXITSTATUS(status) == 0 && used == 0
		&& !ferror(errors))
		return (0);
	if (WIFEXITED(status))
		fprintf(stderr, "push_swap exit=%d\n", WEXITSTATUS(status));
	else if (WIFSIGNALED(status))
		fprintf(stderr, "push_swap killed by signal %d\n", WTERMSIG(status));
	if (used != 0)
	{
		fputs("push_swap stderr: ", stderr);
		fwrite(buffer, 1, used, stderr);
		if (used == sizeof(buffer))
			fputs(" [capture capped at 512 bytes]", stderr);
		fputc('\n', stderr);
	}
	if (ferror(errors))
		fputs("could not read captured stderr\n", stderr);
	return (-1);
}

static int	run_medium(const int *values, int size, int quoted)
{
	char	args[MEDIUM_MAX_VALUES * INT_ARG_BYTES];
	char	*argv[MEDIUM_MAX_VALUES + 3];
	FILE	*output = tmpfile();
	FILE	*errors = tmpfile();
	pid_t	pid;
	int		status;
	int		count = -1;

	assert(size > 0 && size <= MEDIUM_MAX_VALUES);
	assert(output != NULL && errors != NULL);
	build_argv(argv, args, values, size, quoted);
	pid = fork();
	if (pid == 0)
		exec_medium(argv, fileno(output), fileno(errors));
	if (pid < 0)
		perror("fork");
	else if (wait_for_medium(pid, &status) == 0 && check_exit(status, errors) == 0)
	{
		rewind(output);
		count = replay_medium(output, values, size);
	}
	fclose(output);
	fclose(errors);
	return (count);
}

/* A zero limit means replay only; all other limits are exclusive. */
static void	check_medium(const char *label, const int *values, int size,
		int quoted, int limit)
{
	int	moves = run_medium(values, size, quoted);

	if (moves < 0)
		fprintf(stderr, "FAIL %s: CLI or replay failed\n", label);
	assert(moves >= 0);
	if (limit && moves >= limit)
		fprintf(stderr, "FAIL %s: %d moves; expected < %d\n", label, moves, limit);
	assert(!limit || moves < limit);
	printf("OK! %s: %d moves", label, moves);
	if (limit)
		printf("; limit < %d", limit);
	putchar('\n');
}

static void	max_extraction_input(int *values, int size)
{
	int	q = 1;
	int	start = 0;
	int	mid;
	int	end;
	int	chunk;

	while ((q + 1) * (q + 1) <= size)
		q++;
	for (int i = 0; i < q; i++)
	{
		chunk = size / q + (i < size % q);
		mid = start + chunk / 2;
		end = start + chunk;
		/* Both halves ascend in B, putting each maximum last in its prefix. */
		for (int value = end - 1; value >= mid; value--)
			*values++ = value;
		for (int value = start; value < mid; value++)
			*values++ = value;
		start = end;
	}
}

static int	is_monotone(const int *values, int size)
{
	int	ascending = 1;
	int	descending = 1;

	for (int i = 1; i < size; i++)
	{
		ascending &= values[i - 1] < values[i];
		descending &= values[i - 1] > values[i];
	}
	return (ascending || descending);
}

static void	shuffle_input(int *values, int size, uint32_t seed)
{
	uint32_t	state = seed;
	int			j;
	int			tmp;

	for (int i = 0; i < size; i++)
		values[i] = i;
	do
	{
		for (int i = size - 1; i > 0; i--)
		{
			/* Fisher-Yates with a local, reproducible 32-bit generator. */
			state = state * 1664525u + 1013904223u;
			j = (state >> 8) % (i + 1);
			tmp = values[i];
			values[i] = values[j];
			values[j] = tmp;
		}
	} while (is_monotone(values, size));
}

static void	test_performance_at_size(int size, int limit)
{
	const unsigned int	seeds[] = {0, 1, 42, 1337, 2026};
	int					values[MEDIUM_MAX_VALUES];
	char				label[64];

	for (int i = 0; i < size; i++)
		values[i] = size - i;
	snprintf(label, sizeof(label), "reverse n=%d", size);
	check_medium(label, values, size, 0, limit);
	max_extraction_input(values, size);
	snprintf(label, sizeof(label), "adversarial n=%d", size);
	check_medium(label, values, size, 0, limit);
	for (size_t i = 0; i < sizeof(seeds) / sizeof(*seeds); i++)
	{
		shuffle_input(values, size, seeds[i]);
		snprintf(label, sizeof(label), "random n=%d seed=%u", size, seeds[i]);
		check_medium(label, values, size, 0, limit);
	}
}

static void	test_medium_performance(int enforce_budget)
{
	test_performance_at_size(100, enforce_budget ? 2000 : 0);
	test_performance_at_size(500, enforce_budget ? 12000 : 0);
}

static void	test_sorted_inputs(void)
{
	const int	singleton[] = {7};
	const int	sorted[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

	check_medium("singleton", singleton, 1, 0, 1);
	check_medium("already sorted", sorted, 11, 0, 1);
}

static void	test_small_unsorted_inputs(void)
{
	const int	pair[] = {2, 1};
	const int	extremes[] = {INT_MAX, -1, INT_MIN, 0, 1};

	check_medium("reverse pair", pair, 2, 0, 0);
	check_medium("signed extremes (quoted)", extremes, 5, 1, 0);
}

static void	test_chunk_boundaries(void)
{
	const int	sizes[] = {8, 9, 10, 11, 483, 484, 485};
	int			values[MEDIUM_MAX_VALUES];
	char		label[64];
	int			size;

	for (size_t j = 0; j < sizeof(sizes) / sizeof(*sizes); j++)
	{
		size = sizes[j];
		/* Alternate high and low ranks around chunk-count transitions. */
		for (int i = 0; i < size; i++)
			values[i] = i % 2 == 0 ? size - 1 - i / 2 : i / 2;
		snprintf(label, sizeof(label), "chunk boundary n=%d", size);
		check_medium(label, values, size, 0, 0);
	}
}

static void	test_chunk_sort_cli(int budget)
{
	puts("Starting tests for push_swap --medium...");
	if (!budget)
	{
		test_sorted_inputs();
		test_small_unsorted_inputs();
		test_chunk_boundaries();
	}
	test_medium_performance(budget);
}

int	main(int argc, char **argv)
{
	if (argc == 1)
		test_chunk_sort_unit();
	else if (argc == 2 && strcmp(argv[1], "--cli") == 0)
		test_chunk_sort_cli(0);
	else if (argc == 2 && strcmp(argv[1], "--budget") == 0)
		test_chunk_sort_cli(1);
	else
	{
		fprintf(stderr, "Usage: %s [--cli|--budget]\n", argv[0]);
		return (2);
	}
	return (0);
}
