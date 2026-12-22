*This project has been created as part of the 42 curriculum by arozados, jcervera.*

# push_swap

> Because Swap_push doesn't sound as natural.

## Description

**push_swap** is a 42 algorithmic project: sort a stack (`stack a`) of integers
using a second, auxiliary stack (`stack b`) and a very limited set of
instructions (`sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`, `rr`, `rra`, `rrb`,
`rrr`), while minimizing the number of operations generated.

The program receives the list of integers as arguments, computes the shortest
possible sequence of instructions needed to sort `a` in ascending order, and
prints it to `stdout`, one instruction per line.

Instead of implementing a single sorting algorithm, the project integrates
**four different strategies** with distinct complexity classes, plus an
**adaptive** mode that automatically picks the most suitable one based on how
disordered the input is (see [Algorithms implemented](#algorithms-implemented)).

## Instructions

### Build

```sh
make        # builds libft and the push_swap binary
make clean  # removes the .o files
make fclean # removes .o files and the binary
make re     # fclean + all
```

The `Makefile` first builds `libft` (via its own `Makefile`, in `libft/`) and
then links `push_swap`, using `cc` with `-Wall -Wextra -Werror`, without relink.

### Usage

```sh
./push_swap [--simple|--medium|--complex|--adaptive] <list of integers>
```

- The list of integers is the initial `stack a` (the first argument ends up on
  top of the stack).
- The strategy selector is **optional**:
  - `--simple`: forces the O(n²) algorithm (adapted *selection sort*).
  - `--medium`: forces the O(n·√n) algorithm (*chunk sort*).
  - `--complex`: forces the O(n log n) algorithm (*radix sort*).
  - `--adaptive`: forces adaptive mode. This is the **default behavior** when
    no selector is given.
- With no arguments, the program prints nothing and returns control.
- On any invalid input (non-integers, out of `int` range, duplicates,
  malformed flags, etc.), `Error` is printed to `stderr`.

```sh
$ ./push_swap 2 1 3 6 5 8
sa
pb
pb
pb
ra
rb
ra
rb
pa
pa
pa
```

### Benchmark mode (`--bench`)

The optional `--bench` flag adds, on `stderr`, a report after sorting with the
disorder index, the strategy and complexity class used, the total number of
operations, and the breakdown per operation type. The regular instruction
stream still goes to `stdout`, so both can easily be separated:

```sh
$ ARG="4 67 3 87 23"; ./push_swap --bench --adaptive $ARG 2> bench.txt
$ cat bench.txt
[bench] disorder index: 40.00%
[bench] strategy: adaptive (chunk sort) - O(n*sqrt(n))
[bench] total operations: 13
[bench] sa: 0
[bench] sb: 0
...
```

### Verifying the result

The project does not include (bonus not implemented) its own `checker`. To
verify the result by hand, check that applying the printed sequence to the
input stack leaves it sorted in ascending order, for example with the
reference `checker` provided by 42:

```sh
$ ARG="4 67 3 87 23"; ./push_swap $ARG | ./checker_linux $ARG
OK
```

## Algorithms implemented

All strategies generate only Push_swap instructions (`sa`, `sb`, `ss`, `pa`,
`pb`, `ra`, `rb`, `rr`, `rra`, `rrb`, `rrr`); complexity is measured in
**number of Push_swap operations**, not in the theoretical cost of a
traditional array-based algorithm.

### 1. Simple — O(n²): *selection sort* (`--simple`, `selection_sort.c`)

On each round, it finds the element in `a` whose total rotation cost (towards
`a` + towards `b`) is lowest (`find_best_move`/`cost_utils.c`), brings it to
the top via the shortest path (`move_to_top`, choosing `ra`/`rra` or
`rb`/`rrb` as needed) and pushes it onto `b`, which is kept in descending
order so that, at the end, it only needs to be rotated to its maximum and
unloaded back onto `a` with `pa`. It is O(n) per placed element, O(n²) in
total: simple and correct, but inefficient for large inputs.

### 2. Intermediate — O(n·√n): *chunk sort* (`--medium`, `chunk_sort.c`)

Splits `a` into `q ≈ √n` chunks based on each value's rank. Each chunk is
split between `a` and `b`: the upper half of the chunk is inserted at the
front of `b` and the lower half at the back, so that, once finished, each
chunk is already sorted within `b` (`push_chunks`/`push_until_bound`). The `q`
chunks are then rebuilt back into `a`, from the highest-value chunk to the
lowest (`unload_chunk`), returning the upper half of each one first. With
`q ≈ √n` chunks of size `≈ √n`, each element moves O(√n) times: O(n·√n) in
total.

### 3. Complex — O(n log n): *radix sort* (`--complex`, `radix_sort.c`)

An adaptation of an *LSD radix sort* to the two-stack model. It first
normalizes the values of `a` to the `0..n-1` range (`normalize`/
`count_smaller`), so it can work with non-negative integers of at most
`⌈log₂ n⌉` bits. For each bit, from least to most significant, it scans `a`
once: if the bit is 1 it rotates it (`ra`, it ends up at the bottom), if it is
0 it moves it to `b` (`pb`); once the pass is done, `b` is unloaded back onto
`a` with `pa` (`radix_pass`). After `⌈log₂ n⌉` passes of O(n) each, `a` ends
up sorted: O(n log n).

### 4. Adaptive (`--adaptive`, default) — selection by disorder index

A custom design that, instead of always applying the same algorithm, first
measures `a`'s **disorder index** (see below) and picks the internal method
with the best cost/benefit ratio for that degree of disorder, before moving a
single element:

| Size / disorder            | Internal strategy          | Complexity    |
|-----------------------------|-----------------------------|---------------|
| `size(a) ≤ 5`               | *small sort* (closed-form cases, ≤ 12 ops for 5 elements) | O(1) |
| `disorder < 0.2`            | adapted *bubble sort* (`bubble_sort.c`) | O(n) |
| `0.2 ≤ disorder < 0.5`      | *chunk sort* (same as `--medium`)        | O(n·√n) |
| `disorder ≥ 0.5`            | *radix sort* (same as `--complex`)       | O(n log n) |

**Justification of the thresholds:**

- **`size(a) ≤ 5`** is solved with fixed-case tables (`sort_small.c`): for 5
  elements or fewer, the cost of any general algorithm is higher than that of
  a closed-form solution, and the cutoff matches the classic Push_swap case
  (≤ 5 ⇒ ≤ 12 operations).
- **`disorder < 0.2`**: with fewer than 1 in 5 pairs inverted, the input is
  almost sorted and very few elements are displaced from their final
  position. A *bubble sort* without wrap-around converges in very few full
  passes when there are barely any inversions, giving an effective O(n) cost
  in this regime (≈ O(1) passes · O(n) per pass), far below what it would
  cost to apply *chunk sort* or *radix sort* to an input that barely needs
  it.
- **`0.2 ≤ disorder < 0.5`**: moderate disorder no longer converges in a few
  *bubble sort* passes (too many scattered inversions), but it also doesn't
  reach the chaos that would justify paying for the `⌈log₂ n⌉` full passes of
  *radix sort*. *Chunk sort* spreads the cost more evenly (O(n·√n)) and
  benefits from the fact that a good part of each block already lands close
  to its final position.
- **`disorder ≥ 0.5`**: from half of all pairs being inverted onward, the
  input approaches maximum disorder (the 1.0 case being the exactly reversed
  order). At that point no method based on "exploiting partial order" pays
  off, and the fixed O(n log n) cost of *radix sort*, independent of the
  actual disorder, is the most predictable and cheapest option.

These cutoffs (0.2 and 0.5) were set empirically using the `--bench` mode on
random lists of different sizes, comparing the total operations of each
internal strategy across disorder ranges and keeping the one that, on
average, produced fewer Push_swap moves in that range.

### Disorder index

Computed **before any move** is applied (`bench.c: compute_disorder`), as the
ratio of out-of-order pairs over the total number of possible pairs:

```
mistakes = number of pairs (i, j), i before j, with a[i] > a[j]
total_pairs = n·(n-1)/2
disorder = mistakes / total_pairs      // 0 if the list is empty or has 1 element
```

`0.0` means `a` is already sorted; `1.0` is maximum disorder (exactly reversed
order); intermediate values indicate partial order.

### Time and space bounds (Push_swap model)

| Strategy         | Push_swap operations    | Extra memory          |
|-------------------|-------------------------|------------------------|
| *small sort*       | O(1) (≤ 12 for n ≤ 5)   | O(1)                   |
| *bubble sort*       | O(n) in the low-disorder regime (up to O(n²) in the theoretical worst case) | O(1) |
| *selection sort*    | O(n²)                   | O(n) (stack `b`)       |
| *chunk sort*        | O(n·√n)                 | O(n) (ranks + stack `b`) |
| *radix sort*        | O(n log n)              | O(n) (temporary rank array) |
| *adaptive*          | O(n) / O(n·√n) / O(n log n) depending on disorder (see table) | O(n) (stack `b` + the chosen method's auxiliary structures) |

All strategies use at most linear auxiliary memory in `n` (stack `b` itself,
and in `chunk_sort`/`radix_sort` a `rank`/temporary array of size `n`); none
allocates memory proportional to the number of operations generated.

## Resources

### References

- [Big-O notation — Wikipedia](https://en.wikipedia.org/wiki/Big_O_notation)
- [Sorting algorithm — Wikipedia](https://en.wikipedia.org/wiki/Sorting_algorithm)
- [Radix sort — Wikipedia](https://en.wikipedia.org/wiki/Radix_sort)
- [Selection sort — Wikipedia](https://en.wikipedia.org/wiki/Selection_sort)
- [Bubble sort — Wikipedia](https://en.wikipedia.org/wiki/Bubble_sort)
- 42 Madrid campus notes and discussions on classic Push_swap strategies
  (*turk algorithm*, chunk/bucket-based sorting).

### AI usage

During development, an AI coding assistant was used occasionally for:

- Discussing and comparing design approaches for the adaptive strategy (which
  disorder thresholds to try, which data structures to use) before
  implementing it, then reviewing and testing each proposal with `--bench`.
- Helping draft and debug argument validation (`arg_funcs/`), reviewing and
  testing each edge case (out-of-range integers, duplicates, malformed flags)
  by hand before integrating it.
- Reviewing the wording of code comments/documentation and of this
  `README.md`.

No generated code block was incorporated without both members understanding
it, testing it, and being able to explain it; final design decisions and
thresholds were validated by running the program with `--bench` mode.

## Contributions

- **arozados**: argument validation and parsing (`arg_funcs/`), error
  handling, *chunk sort* algorithm (intermediate, O(n·√n)) and its unload
  step (`chunk_sort_unload.c`), *bubble sort* (low-disorder regime), `--bench`
  mode (metrics collection), integration of strategies in `main`.
- **jcervera**: stack data structure and utilities (`lst_funcs/`,
  `cost_utils.c`, `move_utils.c`), *selection sort* algorithm (simple, O(n²)),
  *radix sort* (complex, O(n log n)), *sort_small* (n ≤ 5 cases), disorder
  index computation and design of the adaptive strategy.

Both members have reviewed, tested, and can explain the entirety of the
submitted code, including the parts mainly written by the other.
