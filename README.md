# Smart Route Navigation System

DSA Assignment 04, Project 03 (BSSE F25, IIUI)

Finds the shortest route between two cities in a road network with non-negative distances, using Dijkstra's algorithm. Three implementations are compared.

## Implementations

| File | Approach | Time | Space |
|---|---|---|---|
| `src/dijkstra_matrix.cpp` | Adjacency Matrix | O(V²) | O(V²) |
| `src/dijkstra_list_linear.cpp` | Adjacency List + Linear Selection | O(V² + E) | O(V + E) |
| `src/dijkstra_list_heap.cpp` | Adjacency List + Min Heap | O((V + E) log V) | O(V + E) |

## How to Run

```powershell
g++ src/dijkstra_list_heap.cpp -o src/dijkstra_list_heap.exe
Get-Content test-data/sample.txt | .\src\dijkstra_list_heap.exe
```

Input format: number of cities and roads, then one road per line (`city1 city2 distance`), then source and destination. Cities are numbered from 0.

Expected result for the sample: distance **10**, route `0 -> 2 -> 1 -> 3 -> 4`.

## Benchmark

```powershell
g++ -O2 benchmark/benchmark.cpp -o benchmark/benchmark.exe
.\benchmark\benchmark.exe
```

Random connected graphs (fixed seed), average of 5 runs, graph building not timed. Sparse: E = 4V. Dense: E = V²/8.

Results for 5000 cities (ms):

| Graph | Matrix | List + Linear | List + Min Heap |
|---|---|---|---|
| Sparse | 52.00 | 35.75 | 0.97 |
| Dense | 115.42 | 40.96 | 12.54 |

Full results: `results/benchmark_results.csv`

![Sparse graphs](graphs/sparse_graph.png)
![Dense graphs](graphs/dense_graph.png)

## Conclusion

The Min Heap version was the fastest on large graphs, both sparse and dense. The matrix version was the slowest and needs the most memory.