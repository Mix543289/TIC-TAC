*This project has been created as part of the 42 curriculum by dcharbon, lragot.*

# Push Swap

## Description

Push Swap is an algorithmic project written in C. Its goal is to sort a sequence of unique signed integers in ascending order using two stacks (`A` and `B`) and a restricted set of eleven operations, while minimizing the number of instructions generated.

Initially, stack `A` contains the input integers in their original order and stack `B` is empty. At the end, `A` must be sorted with the smallest element on top, and `B` must be empty. Rather than printing the sorted values, the program writes the sequence of operations required to reach that state.

This implementation provides three sorting strategies (Simple, Medium and Complex), an Adaptive mode that selects a strategy based on the initial disorder and input size, and an optional benchmark that reports the number of operations performed.

## Instructions

### Compilation

Requirements: a C compiler (`cc`), Make and a Unix-like environment. The project's Libft is included and built automatically; no external library installation is required.

From the root of the Git repository:

```sh
cd push_swap
make
```

If already inside the `push_swap` directory, simply run `make`.

The executable is named `push_swap`. The project is compiled with `-Wall -Wextra -Werror`.

| Target | Description |
| --- | --- |
| `make` / `make all` | Build the executable and its Libft dependency. |
| `make clean` | Remove object files. |
| `make fclean` | Remove object files, the executable and the Libft archive. |
| `make re` | Perform a full rebuild. |

### Usage

```sh
./push_swap [--simple | --medium | --complex | --adaptive] [--bench] <integers...>
```

| Option | Description |
| --- | --- |
| `--simple` | Force the selection-based algorithm. |
| `--medium` | Force the chunk-based algorithm. |
| `--complex` | Force the greedy cost-based (Turk) algorithm. |
| `--adaptive` | Select a strategy automatically (default). |
| `--bench` | Enable the benchmark report on standard error. |

Only one sorting mode may be specified. The benchmark option is independent and can be combined with any mode. The current parser accepts recognized options in any argument position, but rejects repeated options or conflicting modes.

```sh
./push_swap 3 2 1
./push_swap --simple 5 3 1 4 2
./push_swap --medium "42 -3 10" +7
./push_swap --complex --bench 5 3 1 4 2
./push_swap --adaptive --bench 5 3 1 4 2
```

Arguments can be provided individually or grouped in quoted strings. Values must be unique and within the range of a signed `int` (-2147483648 to 2147483647 on the target platform). Invalid integers, integer overflow, duplicate values, empty or whitespace-only arguments, unknown options and incompatible options produce `Error` on standard error and a nonzero exit status. With no arguments, the program exits silently. Already sorted inputs produce no sorting instructions.

### Checking and benchmarking

Sorting instructions are written to standard output (`stdout`); errors and benchmark information are written to standard error (`stderr`). This separation allows the instruction stream to be passed to a compatible external checker without mixing it with diagnostic information.

```sh
./push_swap --adaptive --bench 3 2 1 > /dev/null
```

Example benchmark output (trailing spaces omitted):

```text
[bench] disorder: 100.00%
[bench] strategy: Adaptive -> Complex / O(n log n)
[bench] total_ops: 2
[bench] sa: 1  sb: 0  ss: 0  pa: 0  pb: 0
[bench] ra: 0  rb: 0  rr: 0  rra: 1  rrb: 0  rrr: 0
```

The complexity label in this output identifies the intended strategy category; it is not a measured or proven asymptotic bound. The limitations of the implemented algorithms are discussed below.

To count instructions on a reproducible input:

```sh
./push_swap --medium 5 3 1 4 2 | wc -l
```

On systems with GNU `shuf`, generate a random permutation of 100 distinct integers and display only the benchmark:

```sh
./push_swap --adaptive --bench $(shuf -i 1-100) > /dev/null
```

If a compatible checker supplied separately by 42 is available, the instructions can also be validated as follows (replace the checker path as needed):

```sh
ARG="5 3 1 4 2"
./push_swap --adaptive $ARG | ./checker_linux $ARG
```

The last example assumes a shell that splits unquoted variables into words, such as Bash. Alternatively, pass the numbers explicitly to both commands. This repository does not currently include a checker executable or a checker build target.

## Technical overview

### Stack operations

| Instruction | Effect |
| --- | --- |
| `sa`, `sb` | Swap the first two elements of A or B. |
| `ss` | Perform both swaps. |
| `pa` | Push the top element of B onto A. |
| `pb` | Push the top element of A onto B. |
| `ra`, `rb` | Move the first element of A or B to the bottom. |
| `rr` | Rotate both stacks. |
| `rra`, `rrb` | Move the last element of A or B to the top. |
| `rrr` | Reverse-rotate both stacks. |

Combined operations count as one instruction. Operations that have no effect on either affected stack are not emitted.

### Data structures and program flow

The stacks are implemented as doubly linked lists. Each node stores its original integer value, its normalized rank and pointers to the previous and next nodes. Each stack maintains a head pointer, a tail pointer and its current size. This allows swaps, pushes and rotations to modify the links directly in constant time.

The application structure (`t_app`) groups the two stacks, the requested options, the benchmark statistics and the initial input size. This keeps the program state explicit and avoids global state for the sorting process.

```text
main
  -> app_init          Initialize stacks, options and statistics
  -> parse_arguments   Validate options and integers; build stack A
  -> app_prepare       Measure disorder and normalize ranks
  -> app_run           Dispatch the selected strategy; report benchmark
  -> app_cleanup       Free both stacks
```

On a parsing or preparation failure, `app_error()` reports the error and releases any nodes already allocated.

### Parsing and preprocessing

Parsing uses two passes: the first validates the command-line options, and the second extracts numeric tokens and appends their values to stack A. Token extraction uses a pointer into the original argument and a length, rather than allocating a separate string for each token. Conversion validates digits and signs, checks integer bounds before multiplication and addition, and rejects duplicate numeric values before allocation.

Before sorting an input of at least two elements, the program computes its disorder and assigns ranks from `0` to `n - 1`. A node's rank is the number of input values strictly smaller than its own. For example, `[42, -3, 10]` becomes `[2, 0, 1]` in terms of ranks. Original values and node order are preserved.

Rank normalization simplifies comparisons and chunk boundaries regardless of the magnitude or sign of the original integers. Duplicate detection, rank normalization and disorder computation use list traversals and each has a quadratic worst-case time cost in the number of integers. These preprocessing costs are separate from the emitted sorting-instruction count.

## Algorithms

The project distinguishes **the number of emitted Push Swap operations** from **the computational work required to choose those operations**. A strategy may produce fewer instructions while spending more CPU time searching for a suitable move.

### Simple — Selection-based sorting

**Implementation:** `src/sort/simple/`

1. Scan A to find the position of its minimum rank.
2. Bring that node to the top using the shorter of forward and reverse rotations (`ra` or `rra`).
3. Push the node to B using `pb`.
4. Repeat until A is empty, then push every node back to A with `pa`.

Because minima are extracted in ascending order, they accumulate in B in descending order. Pushing them back to A reverses that order and produces the required ascending sequence.

**Justification:** this algorithm is straightforward, deterministic and easy to verify. Choosing the shorter rotation direction avoids unnecessary operations. It provides a baseline against which more advanced strategies can be compared and is the strategy assigned to low-disorder inputs above the small-stack threshold.

**Complexity:** repeatedly scanning a shrinking stack and potentially rotating through half of it gives a worst-case O(n²) bound for both internal work and emitted instructions. This implementation still transfers every element on unsorted inputs; low disorder does not by itself guarantee a near-linear instruction count.

### Medium — Chunk-based sorting

**Implementation:** `src/sort/medium/`

The algorithm divides the normalized ranks into consecutive half-open intervals `[start, end)`. The chunk width is `2 * ceil(sqrt(n))`; the final interval is capped at `n`. For example, 100 elements are divided into five chunks of 20 ranks.

1. Process the chunks from lowest to highest rank.
2. Rotate A to reach elements belonging to the current interval and push them to B.
3. After each push, rotate B if the pushed rank is below the midpoint of the current chunk. This places lower ranks deeper in B and leaves higher ranks more accessible.
4. Once all elements have been transferred, repeatedly locate the maximum rank in B, bring it to the top using the shorter rotation direction, and push it back to A.

The largest ranks are returned first, so subsequent smaller ranks are inserted above them, producing ascending order in A.

**Justification:** chunking reduces the need to search for a single precise element in A during each transfer. A square-root-sized chunk balances the number of passes through A with the number of elements grouped together. Doubling the chunk width and partially organizing B reduce the observed instruction count compared with the earlier implementation. The recovery phase remains simple and predictable.

**Complexity:** O(sqrt(n)) chunks, each scanning at most O(n) elements, give an O(n sqrt(n)) upper bound for the transfer phase. The recovery phase repeatedly scans B for its maximum, so its internal computation is O(n²). A straightforward upper bound on the number of recovery rotations is O(n²); a tighter O(n sqrt(n)) bound for the complete emitted sequence is not established here. The benchmark uses O(n sqrt(n)) as the intended Medium strategy category.

### Complex — Greedy cost-based sorting (Turk)

**Implementation:** `src/sort/complex/`

The Turk approach aims to minimize the number of instructions by estimating the rotation cost of candidate insertions.

1. Initialize B with one or two nodes, depending on the input size.
2. For every candidate node in A, locate its insertion target in B so that B remains in circular descending order. If no smaller rank exists, use B's maximum as the wraparound target.
3. Calculate the signed rotation costs for both stacks. Positive costs indicate forward rotations and negative costs indicate reverse rotations. Select the candidate with the lowest estimated rotation cost; the additional push costs one instruction for every candidate.
4. Combine same-direction rotations using `rr` or `rrr`, execute remaining individual rotations and push the selected node to B.
5. Continue until three elements remain in A, then sort these directly.
6. Reinsert the top node of B into its correct circular ascending position in A, repeating until B is empty. If no greater rank exists, insert before A's minimum.
7. Rotate A to bring its minimum rank to the top.

For inputs of two or three elements, dedicated small-stack routines avoid the general insertion process.

For signed rotation costs `ca` and `cb`, the estimated combined rotation cost is:

- `max(abs(ca), abs(cb))` if both rotations have the same nonzero direction;
- `abs(ca) + abs(cb)` otherwise.

The shared rotation instructions are the key optimization: for example, three forward rotations of A and two of B can be executed as two `rr` instructions and one `ra` instead of five separate instructions.

**Justification:** considering the insertion target and the cost of moving both stacks usually yields fewer instructions than selecting elements only by rank. This makes the strategy attractive for larger or highly disordered inputs, although it requires more computation to evaluate candidate moves.

**Complexity and limitation:** Turk is a greedy heuristic, not a radix sort. This implementation does not establish an O(n log n) worst-case bound on emitted instructions. Each insertion may require O(n) rotations, yielding an O(n²) upper bound on instructions. During the A-to-B phase, the code scans A and searches B for each candidate, which can require O(n³) internal computation over the full sort. The O(n log n) label in the benchmark is the intended Complex category, not a proof that this implementation meets that bound. If a strict O(n log n) guarantee is required, the current strategy must be justified further or replaced with a provably bounded algorithm.

### Adaptive — Automatic strategy selection

**Implementation:** `src/adaptive/`

The disorder is the proportion of inverted pairs in the initial stack. An inversion is a pair of elements where the earlier value is greater than the later value.

```text
disorder = number of inversions / (n * (n - 1) / 2)
```

Disorder ranges from `0.0` (ascending order) to `1.0` (descending order), with `0.0` used for fewer than two elements. For example, `[3, 1, 4, 2]` contains three inversions among six pairs, giving 50% disorder.

The current dispatcher applies the following rules in order:

| Condition in Adaptive mode | Selected strategy |
| --- | --- |
| Initial size <= 5 | Complex |
| Disorder < 20% | Simple |
| 20% <= disorder < 50% | Medium |
| Disorder >= 50% | Complex |

The small-stack exception takes precedence over disorder thresholds and benefits from the Complex algorithm's short-input routines. Explicitly requested modes bypass these selection rules. The selected strategy is stored in the statistics before checking whether A is already sorted; no sorting instructions are emitted for an already sorted stack.

**Justification:** disorder provides a straightforward, deterministic way to choose between available strategies without running multiple sorts. Adaptive therefore combines their different trade-offs. It is not a guarantee of choosing the strategy with the fewest operations on every input, and the preprocessing cost remains quadratic.

## Project structure

```text
push_swap/
├── Makefile
├── include/           Structures and function declarations
├── libft/             Local utility library
└── src/
    ├── main.c         Application entry point
    ├── adaptive/     Disorder measurement and strategy selection
    ├── app/          Initialization, preparation, execution and cleanup
    ├── bench/        Operation counters and benchmark reporting
    ├── ops/          The eleven permitted stack operations
    ├── parsing/      Option handling, tokenization and validation
    ├── rank/         Rank normalization
    ├── sort/
    │   ├── simple/   Selection-based sorting
    │   ├── medium/   Chunk-based sorting
    │   └── complex/  Greedy cost-based sorting
    └── stack/        Stack creation, queries and memory management
```

## Validation and performance

During review of this build, an external Python test harness independently replayed emitted operations, verified the resulting stacks and checked benchmark counters, disorder and strategy selection. It is not part of the submitted source tree.

All 1,188 sorting cases passed (297 inputs for each of the four modes), including every permutation of one to five elements, randomized larger inputs and boundary cases. A separate set of 35 command-line parsing cases also passed.

The following operation counts were measured using the same fixed-seed permutations for each strategy (100 permutations of 100 elements and 20 permutations of 500 elements):

| Strategy | Mean operations (100) | Mean operations (500) |
| --- | ---: | ---: |
| Simple | 1,462.6 | 32,414.7 |
| Medium | 644.4 | 5,753.4 |
| Complex | 558.7 | 5,108.9 |
| Adaptive | 600.2 | 5,282.3 |

These are empirical results, not worst-case guarantees. In particular, Medium and Adaptive completed all 100 tested 100-element permutations in fewer than 700 operations; Adaptive completed 15 of the 20 tested 500-element permutations in fewer than 5,500 operations. Norminette compliance and memory-leak checks were not independently verified during this review.

## Resources

Further reading and technical references:

- [42 Intra](https://intra.42.fr/) — official project subject and evaluation requirements (student access).
- [NIST Dictionary of Algorithms and Data Structures](https://xlinux.nist.gov/dads/) — sorting, data structures and complexity terminology.
- Thomas H. Cormen, Charles E. Leiserson, Ronald L. Rivest and Clifford Stein, *Introduction to Algorithms*, 4th edition — asymptotic analysis, sorting and elementary data structures.
- [Push Swap Turk algorithm explained in 6 steps](https://pure-forest.medium.com/push-swap-turk-algorithm-explained-in-6-steps-4c6650a458c0) — community explanation of cost-based stack sorting.
- [GNU Make manual](https://www.gnu.org/software/make/manual/) — build targets and dependencies.
- [Linux manual pages](https://man7.org/linux/man-pages/) — C/POSIX interfaces, particularly `malloc`, `free` and `write`.
- [Valgrind Quick Start Guide](https://valgrind.org/docs/manual/quick-start.html) — memory error and leak detection.

### Use of AI

ChatGPT was used as a development and learning assistant during this project. Its contributions included:

- Explaining C pointers, linked lists, token parsing, integer overflow checks and memory management, and providing example implementations for study.
- Reviewing parsing and application-structure code and suggesting modular organization and error-handling improvements.
- Comparing the two contributors' versions, identifying incompatible interfaces, proposing solutions for approval, and helping produce an integrated version of the project, including changes to the dispatcher, rank normalization, operations, benchmark and build system.
- Generating test and benchmark code, checking emitted instructions, and suggesting changes to the Medium algorithm's chunk width and organization of stack B.
- Preparing revision diagrams, explanations and this README based on the current implementation.

AI assistance included code generation and modification as well as explanations and review; it was not limited to documentation. The contributors are responsible for reviewing, understanding, testing and explaining the resulting implementation during evaluation. This describes the AI assistance documented in the project's shared development sessions; each contributor should supplement it with any additional AI use not covered here.
