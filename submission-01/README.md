*This project has been created as part of the 42 curriculum by jkian, xin-jili.*
 
# Description
**push_swap** sorts a list of integers using two stacks, **a** and **b**, and a small set of allowed operations. The program does not print the sorted numbers: it prints the **list of operations** that sorts them, one per line, on standard output. The goal is to use as few operations as possible.
 
At the start, stack **a** holds the numbers (the first argument is the top) and stack **b** is empty. At the end, **a** must be sorted in ascending order (smallest on top) and **b** must be empty.
 
The main goal of the project is to learn **algorithmic complexity** in a concrete way: the same input can take a few hundred or tens of thousands of operations depending on the algorithm. The program contains four strategies and can choose one automatically based on how unsorted the input is.
 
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
**Requirements**
- `cc` and `make`
 
**Compiling**
```
make          # builds libft, then push_swap
make clean    # removes object files
make fclean   # removes object files and the program
make re       # rebuilds everything from scratch
```
 
**Running**
```
./push_swap 2 1 3 6 5 8
./push_swap "2 1 3 6 5 8"            # one quoted argument also works
./push_swap --complex 4 67 3 87 23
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
ARG="4 67 3 87 23"; ./push_swap $ARG | ./checker_linux $ARG     # should print OK
ARG="4 67 3 87 23"; ./push_swap $ARG | wc -l                    # number of operations
./push_swap --bench $ARG > /dev/null                            # statistics only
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
## Preparation
1. **Parsing:** flags are read first, then the numbers, either as separate arguments or as one string split on spaces. Each number is checked (digits only, optional sign, fits in an `int`) and duplicates are rejected.
2. **Indexing:** a copy of the numbers is sorted with quicksort, and each element of stack a receives its **index**, meaning its position in the sorted order (0 for the smallest, n−1 for the largest). All algorithms work with these indexes instead of the real values, so they only need to handle 0 to n−1.
3. **Disorder:** before any operation, the program counts every pair of elements where a larger index appears above a smaller one, then divides by the total number of pairs. The result is 0 for a sorted stack and 1 for a fully reversed one. It is stored as an integer in hundredths of a percent, so `--bench` can print it with two decimals without floating point.
4. **Already sorted:** if the disorder is 0, no operation is printed, whatever the strategy.
 
## Simple: selection sort, O(n²)
Find the smallest remaining index in a, rotate it to the top with `ra` or `rra` (whichever direction is shorter), and push it to b. Repeat until a is empty, then push everything back with `pa`. Because the smallest was pushed first, it ends up on top of a.
 
**Upper bound:** each of the n elements needs at most n/2 rotations plus one `pb`, then n `pa` at the end: about n²/2 + 2n operations, so **O(n²)**.
 
## Medium: chunk sort, O(n√n)
The indexes are split into chunks of size √n: 0 to √n−1, then √n to 2√n−1, and so on.
1. **Push to b:** for the current chunk, find the element of that chunk nearest the top or the bottom of a, rotate it to the top the shorter way, and push it to b. When the whole chunk is in b, move on to the next chunk.
2. **Push back to a:** the largest index in b is always near the top or the bottom of b, because it belongs to the last chunk pushed. Rotate it to the top the shorter way and push it to a. Repeat until b is empty. Largest first means a ends up sorted.
 
**Upper bound:** there are √n chunks, and pushing one chunk takes at most about one full turn of stack a, which is O(n), so phase 1 is O(n√n). In phase 2, the largest element is never more than about √n positions from either end of b, so each of the n elements costs O(√n). Total: **O(n√n)**.
 
## Complex: LSD radix sort, O(n log n)
Indexes are processed in binary, one bit at a time, starting from the lowest bit. For each bit, every element of a is looked at once: if the bit is 1 it stays in a (`ra`), and if it is 0 it goes to b (`pb`). Then everything in b returns to a (`pa`). After the last bit, a is sorted.
 
**Upper bound:** the number of bits is ⌈log₂ n⌉. Each bit costs n operations (`ra` or `pb`) plus at most n `pa`, which gives at most 2n·⌈log₂ n⌉ operations: **O(n log n)**.
 
## Adaptive (our design)
| Disorder | Method | Complexity |
|---|---|---|
| 0 | nothing to do | 0 operations |
| 2 to 5 elements | small-number sort | constant (at most about 12 operations) |
| < 20% | Simple (selection sort) | O(n²) |
| 20% to < 50% | Medium (chunk sort) | O(n√n) |
| ≥ 50% | Complex (radix sort) | O(n log n) |
 
**Small numbers** are handled by hand-written cases: 2 elements need at most one `sa`. 3 elements need at most two operations (put the largest at the bottom, then swap if needed). For 4 or 5 elements, the one or two smallest are pushed to b, the remaining three are sorted, and the small ones come back with `pa`.
 
**Why these thresholds:**
- **Low disorder (< 20%):** most elements are already close to their final place, so selection sort usually finds the next smallest element only a few positions from the top. In practice it then costs far less than its O(n²) worst case. For example, 100 numbers with two pairs swapped take 318 operations.
- **Medium disorder (20% to 50%):** the input is only partly ordered, so selection sort would rotate too much. Chunk sort's cost hardly depends on the order inside a chunk, which makes it a safe middle choice.
- **High disorder (≥ 50%):** radix sort does exactly the same number of passes whatever the order, so it is the most predictable choice for heavily mixed input.
- These limits (0.2 and 0.5) are the ones the subject requires for each regime.
 
## Space complexity
All strategies use the two stacks (n nodes in total, **O(n)**) plus a few integer variables (**O(1)**). Parsing and indexing temporarily use one array of n integers, freed before sorting starts.
 
## Measured operation counts (random input)
| Strategy | 100 numbers | 500 numbers |
|---|---|---|
| Simple | ≈ 1,400 | ≈ 32,000 |
| Medium | ≈ 800 | ≈ 8,000 |
| Complex | ≈ 1,080 | ≈ 6,800 |
 
Note: random input has a disorder of about 49–50%, so `--adaptive` usually chooses Medium for it.
 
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
 
