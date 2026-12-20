/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_push_swap.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arozados <arozados@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/05 20:05:55 by jcervera          #+#    #+#             */
/*   Updated: 2026/12/11 03:22:14 by arozados         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PUSH_SWAP_H
# define FT_PUSH_SWAP_H

# include "libft.h"
# include <fcntl.h>
# include <limits.h>
# include <stdlib.h>
# include <unistd.h>

typedef struct s_flags_info
{
	char	*strategy_flag;
	int		has_bench_flag;
	size_t	index_last_flag;
}	t_flags_info;

/**
 * Counts, per operation type, how many Push_swap operations were used
 * to sort the stack. Required by the --bench mode (see subject VI.5).
 *
 * @total: Sum of every counter below.
 */
typedef struct s_bench
{
	int		sa;
	int		sb;
	int		ss;
	int		pa;
	int		pb;
	int		ra;
	int		rb;
	int		rr;
	int		rra;
	int		rrb;
	int		rrr;
	int		total;
	char	*strategy_name;
	char	*strategy_complexity;
}	t_bench;

/**
 * Node of a stack, implemented as a singly linked list.
 * The head of the list is the top of the stack.
 *
 * @value: Integer stored in this node.
 * @next:  Next node (the one below in the stack), or NULL at the bottom.
 * @rank:  Zero-based ordinal, assigned by chunk_sort before use.
 */

typedef struct s_stack
{
	int				value;
	struct s_stack	*next;
	struct s_stack	*before;
	int				rank;
}					t_stack;

/**
 * Result of find_best_move: the cheapest element of A to push to B.
 *
 * @idx_a:    Position of the chosen element in A (0 = top).
 * @target_b: Position in B that must be brought to the top before pb,
 *            so the pushed element lands in its correct place.
 */
typedef struct s_move
{
	int				idx_a;
	int				target_b;
}					t_move;

/**
 * Pair of rotation functions for one stack, so the same code
 * can operate on A (ra/rra) or on B (rb/rrb).
 *
 * @fwd: Rotates the stack upwards (top goes to the bottom): ra or rb.
 * @bwd: Rotates the stack downwards (bottom goes to the top): rra or rrb.
 */
typedef struct s_rot_utils
{
	int				(*fwd)(t_stack **, t_bench *);
	int				(*bwd)(t_stack **, t_bench *);
	t_bench			*moves_amount;
}					t_rot_utils;

/**
 * Bundles a chunk's size and loading-order index for unload_chunk,
 * so the function stays within the 4-argument limit.
 */
typedef struct s_chunk
{
	int	size;
	int	index;
}	t_chunk;

/**
 * Bundles the total stack size and the number of chunks to build for
 * push_chunks, so the function stays within the 4-argument limit.
 */
typedef struct s_chunk_plan
{
	int	size;
	int	count;
}	t_chunk_plan;

/**
 * Bundles one chunk's upper bound and midpoint, plus the running
 * count of elements still to process, for push_until_bound.
 */
typedef struct s_chunk_bounds
{
	int	end;
	int	mid;
	int	*remaining;
}	t_chunk_bounds;
/* arg utilities*/

/**
 * Check if argv contain any of the flags in flag_to_check.
 * @param argc: amount of arguments
 * @param argv: arguments
 * @param flag_to_check: array of flags to check
 * @return 0: argv doesn't contain any of the flags in flag_to_check,
 *         index of the first flag found in argv: argv contain any
 *         of the flags in flag_to_check
 */
int					contain_any_flag(char *argv[], char *flag_to_check[]);

/**
 * Check if argv contain any of the flags in flag_to_check.
 * @param argv: arguments
 * @param strategies: array of strategies flags to check
 * @return t_flags_info: struct with the strategy flag, the bench flag
 *         and the index of the last flag found in argv
 */
t_flags_info		get_flag_info_and_check(char *argv[], char *strategies[]);

/**
 * Indicate whether the received arguments are valid.
 * Print 'Error' when its necessary
 * @return 1: if everything is right. 0: if something has gone wrong.
 */
int					check_numbers(int argc, char *argv[], int num_begin_at);

/**
 * Check that argv[1] is one of the supported strategy options.
 * @return 1 for a valid strategy, 0 when no strategy is specified
 *         or argv[1] is not a valid strategy.
 */
int					check_strategy(int argc, char *argv[]);

t_stack				**convert_args_to_stack(int argc, char *argv[],
						t_stack **a,
						int num_begin_at);
/**
 * Convert a string to a long integer.
 * @param begin_at: pointer to the beginning of the string

 * @param end_at: pointer to the next character after the last character
 *                of the string
 * @return long: the converted long integer
 */
long				strtolong(char *begin_at, char *end_at);

/**
 * this function check if argv contain only spaces or is empty
 * @param argc: amount of arguments
 * @param argv: arguments
 * @param i_arg: the index of the argument to start checking
 * @param i_char: the index of the character to start checking
 * @return 1: argv contain only spaces or is empty, 0: argv contain
 */
int					find_num_in_argv(char *argv[], long num, int i_arg,
						int i_char);

/**
 * Check if argv contain prohibited characters.
 * @param argc: amount of arguments
 * @param argv: arguments
 * @return 1: argv contain prohibited characters,
 *         0: argv contain only allowed characters
 */
int					contain_prohibit_char(int argc, const char *argv[],
						int num_begin_at);

/**
 * Check if argv contain wrong numbers like: - -1231-2, - +21343,
 * + +-21314, --1231, -+21343, ++-21314 + -
 * @param argc: amount of arguments
 * @param argv: arguments
 * @return char*: when argv contain wrong numbers like:
 * - -1231-2 - +21343 + +-21314 --1231 -+21343 ++-21314 + -
 * NULL: when argv contain good numbers like: -1234 or +1234
 * [no space and only one sign and before sign at least one space]
 */
char				*wrong_number_format(int argc, char *argv[],
						int num_begin_at);

/**
 * check if argv contain only int numbers.
 * @return 1: argv contain only int numbers,
	0: argv contain a number bigger than INT_MAX or smaller than INT_MIN
 */
int					have_only_int_nums(int argc, char *argv[],
						int num_begin_at);
/**
 * Check if argv contain duplicated numbers.
 * @param argc: amount of arguments
 * @param argv: arguments
 * @return 1: argv contain duplicated numbers, 0: argv contain unique numbers
 */
int					number_duplicated(int argc, char *argv[], int num_begin_at);
/**
 * Check if argv contain only empty arguments.
 * @param argc: amount of arguments
 * @param argv: arguments
 * @return 1: argv contain only empty arguments,
	0: argv contain at least one non-empty argument
 */
int					is_empty_arg(int argc, char *argv[], int num_begin_at);

/* Stack utilities */

/**
 * Create the first node or add a new node at the end of the linked list
 * @param lst list that will recieve a new node
 * @param value number, which will be owned by the new node
 * @return -1: it wasn't complete successfully or the index where it was add.
 *
 */
ssize_t				add_node(t_stack **lst, int value);

/**
 * Free all the nodes in a linked list and set the pointer to NULL.
 * @param lst pointer to the head of the linked list
 * @return 1: the list was cleared successfully
 */
int					clear_lst(t_stack **lst);

/* Returns the number of nodes in a stack. */
int					lstsize(t_stack *stack);

/**
 * Computes how many rotations are needed to bring the element at
 * `index` to the top, choosing the shorter direction.
 *
 * @param index  Position of the element (0 = top).
 * @param size   Number of elements in the stack.
 * @return       min(index, size - index): the cheapest number of rotations.
 */
int					rotate_cost(int index, int size);

/**
 * Finds the position of the largest value in a stack.
 * Precondition: `b` must not be NULL (its first value is read).
 *
 * @param b  Top node of the stack to search.
 * @return   Index of the maximum value (0 = top). On ties, the first one.
 */
int					max_index(t_stack *b);

/**
 * Finds the closest smaller neighbour of `value`: the largest value in
 * the stack that is still strictly smaller than `value`.
 *
 * @param b      Top node of the stack to search (may be NULL).
 * @param value  Value to compare against.
 * @return       Index of that neighbour (0 = top), or -1 if every value
 *               in the stack is greater than or equal to `value`.
 */
int					smaller_index(t_stack *b, int value);

/**
 * Decides which position of B must be on top before pushing `value`,
 * so B stays in descending (circular) order.
 *
 * @param b      Top node of stack B (may be NULL).
 * @param value  Value from A that is about to be pushed.
 * @return (0 if B is empty); the index of the smaller neighbour if one
 *               exists; otherwise the index of the maximum of B.
 */
int					target_b_index(t_stack *b, int value);

/**
 * Rotates a stack until the element at `index` is on top, using the
 * shortest direction (forward if index <= size - index, else backward).
 *
 * @param stack  Address of the stack head; modified by the rotations.
 * @param index  Position of the target element (0 = top).
 * @param size   Number of elements currently in the stack.
 * @param fn     Rotation functions to use: fn.fwd (ra/rb), fn.bwd (rra/rrb).
 * @return       Nothing. Emits the rotation operations as a side effect.
 */
void				move_to_top(t_stack **stack, int index, int size,
						t_rot_utils fn);

/**
 * Finds the cheapest element of A to push onto B. For each element the
 * cost is: rotations to bring it to the top of A + rotations to bring
 * its target position in B to the top of B. The first minimum wins.
 *
 * @param a       Top node of stack A.
 * @param b       Top node of stack B (may be NULL).
 * @param size_a  Number of elements in A.
 * @param size_b  Number of elements in B.
 * @return        A t_move with the chosen element's index in A (idx_a)
 *                and the index in B to bring to the top (target_b).
 */
t_move				find_best_move(t_stack *a, t_stack *b, int size_a,
						int size_b);

/* Sorting algorithms */

/**
 * Sorts stack A using stack B as auxiliary storage.
 * @param a pointer to stack A
 * @param b pointer to stack B

 * @param operation_amount pointer to the number of operations done
 *                         while sorting.
 * @return pointer to the sorted stack A
 */
t_stack				*selection_sort(t_stack **a, t_stack **b,
						t_bench *bench);

/**
 * Sorts stack A with LSD radix sort on normalized indexes (0..n-1).
 * Replaces each value with its rank in the stack.
 * @return pointer to the sorted stack A, or NULL on malloc failure
 */
t_stack				*radix_sort(t_stack **a, t_stack **b, t_bench *bench);

/**
 * Sorts a stack of up to 5 elements (<= 3 ops for 3, <= 12 for 5).
 * @return pointer to the sorted stack A
 */
t_stack				*sort_small(t_stack **a, t_stack **b, t_bench *bench);

/**
 * Sort A in ascending order using O(n*sqrt(n)) chunks, with B as
 * scratch space. B starts and ends empty. Used for the medium-disorder
 * regime (0.2 <= disorder < 0.5) of the adaptive strategy, and by
 * --medium.
 */
void				chunk_sort(t_stack **a, t_stack **b, t_bench *bench);

/**
 * Moves one chunk from B back to A, returning its upper half first.
 * @param chunk  Chunk size and its zero-based loading-order index.
 */
void				unload_chunk(t_stack **a, t_stack **b, t_chunk chunk,
						t_bench *bench);

/**
 * O(n) regime for low-disorder stacks (disorder < 0.2): repeated
 * bubble passes using only sa/ra, until a full pass needs no swap.
 * @return pointer to the sorted stack A
 */
t_stack				*bubble_sort(t_stack **a, t_bench *bench);

/**
 * @return 1: stack is in ascending order (or empty), 0: otherwise
 */
int					is_sorted(t_stack *stack);

/* Stack operations */

/**
 * Swaps the first two elements of stack A
 * @param lst a list
 * @return 0: fail (NULL params, less than two elements, etc) 1: success
 */
int					sa(t_stack **lst, t_bench *bench);

/**
 * Swaps the first two elements of stack B
 * @param lst a list
 * @return 0: fail (NULL params, less than two elements, etc) 1: success
 */
int					sb(t_stack **lst, t_bench *bench);

/**
 * Moves the first element of A to the first position of B
 * @param lst_a stack A
 * @param lst_b stack B
 * @return 0: fail (NULL params, empty A, etc) 1: success
 */
int					pb(t_stack **lst_a, t_stack **lst_b, t_bench *bench);

/**
 * Moves the first element of B to the first position of A
 * @param lst_a stack A
 * @param lst_b stack B
 * @return 0: fail (NULL params, empty B, etc) 1: success
 */
int					pa(t_stack **lst_a, t_stack **lst_b, t_bench *bench);

/**
 * Moves the first element to the last position
 * @param lst a list
 * @return 0: fail (NULL params, less than two elements, etc) 1: success
 */
int					ra(t_stack **lst, t_bench *bench);

/**
 * The last element go to first position
 * @param lst a list
 * @return 0:fail (NULL params, its not the first element, etc) 1:sucess
 */
int					rra(t_stack **lst, t_bench *bench);

/**
 * Moves the first element to the last position
 * @param lst a list
 * @return 0: fail (NULL params, less than two elements, etc) 1: success
 */
int					rb(t_stack **lst, t_bench *bench);

/**
 * Moves the last element to the first position.
 * @param lst a list
 * @return 0: fail (NULL params, less than two elements, etc) 1: success
 */
int					rrb(t_stack **lst, t_bench *bench);

/* Benchmark (--bench) */

/**
 * Disorder index of `a`, as defined by the subject (VI.3.2): the share
 * of out-of-order pairs, from 0 (sorted) to 1 (fully reversed).
 * Must be called before any sorting move is applied.
 */
double				compute_disorder(t_stack *a);

/** Resets every counter of `bench` to 0 and its strategy fields to "none". */
void				bench_init(t_bench *bench);

/**
 * Prints the --bench report to stderr: disorder index, strategy name
 * and theoretical complexity (read from `bench`), total operations
 * and the count for each operation type.
 */
void				print_bench(double disorder, t_bench *bench);

#endif
