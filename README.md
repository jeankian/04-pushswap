*This project has been created as part of the 42 curriculum by jkian, xin-jili.*
 
# Description
**push_swap** sorts a list of integers using two stacks, **a** and **b**, and a small set of allowed operations. The program does not print the sorted numbers: it prints the **list of operations** that sorts them, one per line, on standard output. The goal is to use as few operations as possible.
 
At the start, stack **a** holds the numbers (the first argument is the top) and stack **b** is empty. At the end, **a** must be sorted in ascending order (smallest on top) and **b** must be empty.
 
The main goal of the project is to learn **algorithmic complexity** in a concrete way: the same input can take a few hundred or tens of thousands of operations depending on the algorithm. The program offers four strategies: simple, medium, complex and adaptive. The adaptive strategy measures the input's disorder (how far it is from being sorted), then automatically chooses a simple, medium or complex method.

## Operations
| Operation | Effect |
|---|---|
| `sa` / `sb` / `ss` | Swap the first two elements of a / b / both |
| `pa` / `pb` | Move the top of b to a / the top of a to b |
| `ra` / `rb` / `rr` | Rotate a / b / both up: the first element becomes the last |
| `rra` / `rrb` / `rrr` | Rotate a / b / both down: the last element becomes the first |
 
## Rules
**Allowed functions**
- `read`, `write`, `malloc`, `free`, `exit`, and our own libft
 
**Code style**
- Follows the 42 Norm
- No `for` loops, `do...while` loops, `switch`/`case`/`default`, `goto`, ternary operators (`? :`) or global variables
 
**Memory**
- No memory leaks: every heap allocation is freed, including on errors
 
# Instructions
**Compiling**
```
make OR make all OR make push_swap      # builds libft, then push_swap
make clean                              # removes object files
make fclean                             # removes object files and the program
make re                                 # rebuilds everything from scratch
```
 
**Running**
```
./push_swap 2 1 3 6 5 8
./push_swap "2 1 3 6 5 8"            # one quoted argument also works
./push_swap --bench --complex 4 67 3 87 23
```
 
**Strategy flags** (optional, placed before the numbers)
| Flag | Strategy |
|---|---|
| `--simple` | Forces the O(n²) algorithm |
| `--medium` | Forces the O(n√n) algorithm |
| `--complex` | Forces the O(n log n) algorithm |
| `--adaptive` | Chooses based on disorder (default when no flag is given) |
| `--bench` | After sorting, prints statistics to standard error |

**Checking the result**
```
ARG="4 67 3 87 23"; ./push_swap --complex $ARG | ./checker_linux $ARG   # should print OK
shuf -i 0-9999 -n 500 > args.txt ; ./push_swap $(cat args.txt) | wc -l                    # number of operations
```
 
**Benchmark output example**
```
[bench] disorder:  48.73%
[bench] strategy:  Adaptive (Medium) / O(n*sqrt(n))
[bench] total_ops:  8108
[bench] sa:  0  sb:  0  ss:  0  pa:  500  pb:  500
[bench] ra:  2965  rb:  989  rr:  0  rra:  2134  rrb:  1020  rrr:  0
```
 
**Errors**
The program prints `Error` followed by a newline on standard error when an argument is not an integer, is outside the `int` range, or appears twice. With no arguments, it prints nothing.
 
# Algorithm
## Why we picked these algorithms

### Simple: selection sort

It follows one rule: find the smallest number, rotate it to the top, push it. This makes it easy to check and explain. It is also cheap when the stack is nearly sorted, which is when adaptive mode uses it.

- Compared with bubble sort: bubble sort swaps neighbours all through the stack, but we can only swap at the top, so it would need constant rotations.
- Compared with insertion sort: insertion sort must find the right place for every number, which is harder to write.

### Medium: chunk sort

It works on one group of √n numbers at a time, so we only need to remember the current chunk.

- Compared with block-based partitioning: with only two stacks, several blocks would sit on top of each other, and we would have to remember where each one ends.
- Compared with bucket sort with √n buckets: normal bucket sort needs a separate place for each bucket, but we only have `b`. Chunk sort is basically bucket sort adapted to two stacks: we fill the buckets one after another in `b`.
- Compared with range-based sorting: this is the closest method to ours. Its limit goes up by 1 after every push, so the groups get mixed in `b`. Our limit only goes up when a whole chunk is finished, so each chunk stays together. The largest number is therefore always within about √n places of the top or bottom of `b`, which makes the maximum number of moves easy to calculate.

### Complex: LSD radix sort

It repeats the same simple pass on the whole stack, once per bit. It has no groups to remember and no pivots to choose.

- Compared with MSD radix sort: MSD starts from the highest bit and splits the numbers into groups, so we would have to track where each group ends.
- Compared with merge sort: merge sort joins many small sorted groups, and we would have to remember where each one ends.
- Compared with quick sort: quick sort keeps splitting the numbers into smaller groups, and we would have to remember the size of each one. Bad pivots can also make it O(n²).
- Compared with heap sort: heap sort often swaps numbers that are far apart, and each of those swaps would cost many rotations.
- Compared with a binary indexed tree: it only helps to count numbers. It does not move them, so we would still need another sorting method.





## Simple: selection sort, O(n²)

1. Find the smallest index in `a`.
2. Rotate it to the top the shorter way (`ra` or `rra`) and push it to `b`.
3. Repeat until `a` is empty, then push everything back with `pa`.

**Upper bound:** each element needs at most n/2 rotations, one `pb` and one `pa`. Total: about n²/2 + 2n, so **O(n²)**.

## Medium: chunk sort, O(n√n)

The indexes are split into about √n chunks of size √n. This size balances the cost of the two phases.

1. **Push to `b`:** take the element of the current chunk nearest the top or bottom of `a`, rotate it to the top and push it. When the chunk is finished, start the next one.
2. **Push back to `a`:** rotate the largest index in `b` to the top the shorter way and push it. Repeat until `b` is empty.

**Upper bound:**
- **Phase 1:** we always take the nearest element of the chunk. Each time we change direction, the distance at least doubles, so these trips add up to O(n) per chunk. With √n chunks, this gives O(n√n).
- **Phase 2:** the largest index is always within about √n positions of the top or bottom of `b`, so n elements cost O(n√n).
- **Total:** **O(n√n)**.

## Complex: LSD radix sort, O(n log n)

Indexes are read in binary, starting from the lowest bit. For each bit:

1. Check every element of `a` once. If the bit is 1, keep it in `a` (`ra`). If it is 0, push it to `b` (`pb`).
2. Push everything in `b` back to `a` (`pa`).

Each pass keeps the order made by the earlier passes, so `a` is sorted after the last bit.

**Upper bound:** there are ⌈log₂ n⌉ bits, and each costs at most 2n operations. Total: at most 2n·⌈log₂ n⌉, so **O(n log n)**.

## Adaptive (our design)

The program measures the disorder before any move, then uses the first matching row:

| Case | Method | Complexity |
|---|---|---|
| Disorder = 0 | Nothing to do | 0 operations |
| 2 to 5 elements | Small sort | O(1), at most about 12 operations |
| Disorder < 0.2 | Simple | O(n²) |
| 0.2 ≤ disorder < 0.5 | Medium | O(n√n) |
| Disorder ≥ 0.5 | Complex | O(n log n) |

**Small sort:**
- **2 elements:** at most one `sa`.
- **3 elements:** put the largest at the bottom, then swap if needed (at most two operations).
- **4 or 5 elements:** push the one or two smallest to `b`, sort the other three, then push back with `pa`.

**Why these thresholds:** the subject requires the limits 0.2 and 0.5. They suit our algorithms:
- **Low:** the next smallest element is usually near the top, so selection sort costs far less than its worst case. For example, 100 numbers with two pairs swapped take 318 operations.
- **Medium:** selection sort would rotate too much. Chunk sort depends less on the starting order.
- **High:** radix sort makes the same number of passes whatever the order, so its cost is predictable.

Trade-off: at 100 numbers, our chunk sort uses fewer operations than radix sort. At 500, radix wins because n log n grows more slowly than n√n. We use radix for high disorder because the subject requires O(n log n) there, and it scales better.

## Space complexity

The two stacks hold n nodes in total, so all strategies use **O(n)** memory, plus a few integer variables (**O(1)**). Parsing and indexing use one temporary array of n integers, freed before sorting.
Quicksort is only used to sort the temporary array and give each number its index. Its recursion can go at most n levels deep, so memory stays O(n).

## Measured operation counts (random input)

| Strategy | 100 numbers | 500 numbers |
|---|---|---|
| Simple | ≈ 1,400 | ≈ 32,000 |
| Medium | ≈ 800 | ≈ 8,000 |
| Complex | ≈ 1,080 | ≈ 6,800 |

Random input has a disorder of about 50%, so `--adaptive` may choose Medium or Complex.

# Resources
- [Big O notation — Wikipedia](https://en.wikipedia.org/wiki/Big_O_notation)
- [Selection sort — Wikipedia](https://en.wikipedia.org/wiki/Selection_sort)
- [Radix sort — Wikipedia](https://en.wikipedia.org/wiki/Radix_sort)
- [Quicksort — Wikipedia](https://en.wikipedia.org/wiki/Quicksort)
- [Inversion (discrete mathematics) — Wikipedia](https://en.wikipedia.org/wiki/Inversion_(discrete_mathematics)) (the idea behind the disorder metric)
- [GNU make manual](https://www.gnu.org/software/make/manual/make.html), especially "Types of Prerequisites" (order-only prerequisites)
- [Valgrind Quick Start Guide](https://valgrind.org/docs/manual/quick-start.html)
- [42's Norminette](https://github.com/42School/norminette)
 
**How AI was used:**
AI was explicitly instructed not to provide code. It was used to explain and illustrate concepts to strengthen our understanding, as a sounding board for our ideas, and to talk through different ways a given part of the subject could be implemented.
 
- **Concepts:** stacks and linked lists, Big O in the push_swap operation model, the disorder metric, chunk and radix sorting, and how `make` decides what to rebuild
- **Code review:** pointed out compile errors, logic bugs (for example in the small-number sort), memory leaks and Norm errors in code we wrote, which we then fixed ourselves
- **Testing:** suggested test cases (already sorted input, 3 and 5 numbers, duplicates, overflow, empty strings, 100 and 500 random numbers) and how to check for relinking and leaks
- **README:** helped structure and word this file
 
# Contributions
- **xin-jili:** stack creation and indexing, quicksort, the simple algorithm, the small-number sort, the complex (radix) algorithm, Makefile
- **jkian:** parsing and error handling, disorder metric, the medium (chunk) algorithm, the adaptive strategy, benchmark mode, README
- **Both:** operations, design of the adaptive thresholds, `main`, testing, and debugging
 
# Files
- `src/00_main.c`: `main()` and strategy selection
- `src/01_parsing.c`, `src/02_parsing_utils.c`: flags, number checks, duplicates
- `src/03_create_index_stacks.c`, `src/04_create_stacks_utils.c`, `src/05_sort_array_utils.c`: building stack a and giving each element its index
- `src/06` to `src/09`: the push, swap, rotate and reverse rotate operations
- `src/10_compute_disorder.c`: the disorder metric
- `src/20_simple_algo.c`, `src/30_medium_algo.c`, `src/31_medium_algo_utils.c`, `src/40_complex_algo.c`: the three sorting strategies
- `src/50_adaptive_algo.c`, `src/51_small_num_algo.c`: the adaptive strategy and small-number sort
- `src/60_algo_utils.c`: shared helpers
- `src/70_bench.c`: `--bench` output
- `includes/push_swap.h`: structures and prototypes
- `libft/`: our libft
- `Makefile`, `README.md`
 