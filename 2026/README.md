# My Advent of Code 2026 Solutions

[[Home]](/README.md) | [[2020]](/2020/README.md) [[2021]](/2021/README.md) [[2024]](/2024/README.md) [[2026]](/2026/README.md)

---

For 2026, I am implementing all solutions in C using only the standard library.

| Day | Puzzle | Stars | Approach & Key Concepts |
| :--- | :--- | :---: | :--- |
| [Day 1](day-1/1.c) | Dusty Shed | ⭐⭐ | Frequency counting, `qsort` comparator, array traversal |

## How to Run

Provide your own puzzle input as `input.txt` inside the corresponding day folder (`day-1`, `day-2`, etc.):

```sh
# Navigate to a solution folder (e.g., day-1)
cd day-<day>

# Compile with warnings enabled and optimization (e.g., 1.c)
gcc -std=c23 -Wall -Wextra -Wpedantic -O2 <day>.c -o solution

# Run the solution with input
./solution input.txt
