# IUT ACM Workshop Practice & Examples (2016) — C11

<p align="center">
  <img src="assets/acm-banner.png" alt="IUT ACM/ICPC Workshop 2016 Banner" width="40%">
</p>

Personal C11 practice solutions and algorithmic examples compiled from an ACM/ICPC preparation workshop I attended at Isfahan University of Technology (IUT) in 2016, taught by [Saleh Ashkboos](https://scholar.google.com/citations?hl=en&user=N3RteqgAAAAJ&view_op=list_works&sortby=pubdate).

<!-- https://news.iut.ac.ir/fa/news/29444 -->

This repository contains self-solved practice exercises and reference implementations from the workshop rather than official contest problem sets. All solutions are written in pure standard C11 without external libraries, focusing on manual memory management, custom data structures, and optimal asymptotic complexity.

## Practice Index

| # | Problem | Category | Time Complexity | Space Complexity |
|---|---------|----------|-----------------|------------------|
| 01 | [Shortest Path Network](problems/01_shortest_path_network/) | Graph Theory (Dijkstra + Binary Heap) | O((V + E) log V) | O(V + E) |
| 02 | [Minimum Spanning Network](problems/02_minimum_spanning_network/) | Graph Theory (Kruskal + DSU) | O(E log E) | O(V + E) |
| 03 | [Interval Scheduling](problems/03_interval_scheduling/) | Greedy Algorithms | O(N log N) | O(N) |
| 04 | [Resource Allocation](problems/04_knapsack_budget/) | Dynamic Programming (0/1 Knapsack) | O(N * W) | O(W) |
| 05 | [Khayyam-Pascal Triangle](problems/05_khayyam_pascal_triangle/) | Combinatorics / Dynamic Programming | O(N^2) | O(N) |

## Build and Run

Requires `gcc` (C11 support).

Compile all solutions:
```bash
make
```

Run automated checks against all sample test cases:
```bash
make test
```

Compile and run a single problem manually:
```bash
gcc -O2 -Wall -Wextra -std=c11 problems/01_shortest_path_network/solution.c -o sol01
./sol01 < problems/01_shortest_path_network/sample_in.txt
```

Clean compiled binaries:
```bash
make clean
```
