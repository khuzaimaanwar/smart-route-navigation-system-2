# Smart Route Navigation System

**DSA Assignment 04 — Project 03**  
**Language:** C++

## Overview

This project explores shortest-route calculation in a weighted road network using Dijkstra's algorithm. The goal is to implement and compare different graph representations and priority-selection approaches.

## Planned Implementations

1. **Adjacency Matrix + Dijkstra** — graph stored in a 2D matrix.
2. **Adjacency List + Linear Selection** — graph stored as adjacency lists; the next minimum-distance vertex is selected by linear search.
3. **Adjacency List + Min Heap** — graph stored as adjacency lists; a min-priority queue selects the next vertex.

> Implementation and benchmark results will be added as the project is developed. No performance claims are made until the programs are tested.

## Repository Structure

```text
smart-route-navigation-system-2/
├── README.md
├── src/          # C++ implementations
├── test-data/    # Input graphs and test cases
├── benchmark/    # Benchmark instructions/scripts
├── results/      # Measured output and timing data
├── graphs/       # Comparative charts
└── report/       # Assignment report
```

## Build and Run

Build commands and usage examples will be added after the source files are committed.

## Testing and Benchmarking

All implementations will be tested with the same graph inputs so their correctness and execution time can be compared fairly. Benchmark results will be documented with the test environment and input sizes.

## Complexity Analysis

The final report will include the time and space complexity of each implementation, based on the actual code and the graph representation used.

## Team / Course Information

- Course: Data Structures and Algorithms
- Assignment: 04
- Selected project: 03 — Smart Route Navigation System

## Project Status

- [ ] Implement matrix-based Dijkstra
- [ ] Implement adjacency-list Dijkstra with linear selection
- [ ] Implement adjacency-list Dijkstra with min heap
- [ ] Add test cases and verify correctness
- [ ] Run benchmarks and save results
- [ ] Add comparative charts
- [ ] Complete the assignment report
