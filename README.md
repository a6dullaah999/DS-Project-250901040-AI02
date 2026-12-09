# Fuzzy Roman-Urdu Name Retrieval

Linked List vs Binary Search Tree vs AVL Tree with Phonetic Keys

- **Student:** Sheikh Muhammad Abdullah
- **Reg. No.:** 250901040
- **Section:** AI02
- **Course:** 209111 Data Structures, Fall 2026, IST

## Problem statement

Roman-Urdu has no standard spelling, so one name appears in many variants
(Muhammad / Mohammad / Muhammed). Given a query and an edit-distance
threshold k, retrieve all stored names within k edits.

## Data structures compared

1. Singly linked list: full scan with Levenshtein distance (baseline and ground truth)
2. Unbalanced binary search tree keyed by a phonetic code (buckets for equal keys)
3. AVL tree keyed by the same phonetic code (rotations keep it balanced)

All three are implemented from scratch in C++, together with our own
dynamic array (DynArray). Only std::string is used from the standard library.

## Repository layout

- `src/` data structures, benchmark harness, CLI driver
- `data_scripts/generate_names.py` dataset generator (seeded, reproducible)
- `benchmarks/` CSV results, plot script and charts
- `data/sample_names.txt` small sample (large datasets are generated, not committed)

## Build and run

Requirements: g++ 13 (MinGW), Python 3, matplotlib.

    python data_scripts/generate_names.py
    g++ -std=c++17 -O2 -Wall -o build/cli src/main.cpp
    ./build/cli.exe

    g++ -std=c++17 -O2 -Wall -o build/benchmark src/benchmark.cpp
    ./build/benchmark.exe
    g++ -std=c++17 -O2 -Wall -o build/bench_sorted src/bench_sorted.cpp
    ./build/bench_sorted.exe
    python benchmarks/plot_results.py

The CLI menu loads a dataset, answers interactive fuzzy queries on all three
structures and runs a 10,000-operation mixed stress test.

## Benchmark summary (this machine)

| N | Structure | Build (ms) | Memory (MB) | Height |
|---|---|---|---|---|
| 10,000 | List | 0.55 | 0.38 | - |
| 10,000 | BST | 3.88 | 0.90 | 28 |
| 10,000 | AVL | 3.82 | 0.94 | 15 |
| 100,000 | List | 6.71 | 3.84 | - |
| 100,000 | BST | 39.75 | 4.86 | 35 |
| 100,000 | AVL | 35.10 | 4.91 | 15 |

Ascending-key input (BST vs AVL): at N = 20,000 the BST builds in 1530 ms with
height 20000, the AVL in 7.6 ms with height 15.

Stress test (10,000 mixed operations, searches at k = 2): list 11445 ms,
BST 7.36 ms, AVL 7.44 ms.

Query time at N = 100,000, k = 2 (list / BST / AVL): vowel-swap queries
26.6 / 0.0106 / 0.0092 ms, random typos 28.2 / 0.0036 / 0.0035 ms.

Recall of the tree indexes against the list (N = 100,000, k = 2): vowel-swap
queries 74.4%, random typos 14.1%. At N = 10,000 the vowel-swap recall is
96.4% (k=1), 77.7% (k=2), 35.5% (k=3); random typos 23.0%, 17.1%, 8.3%.

Charts: `benchmarks/plot_*.png`.

## Notes

- Memory counts bytes allocated by our own nodes and arrays; it excludes
  allocator overhead and short-string internals.
- Tree query times are near timer resolution, so small differences are noise.
