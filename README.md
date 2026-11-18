# Time Travel Paradox Detection and Timeline Optimization

## 1. Project Overview

**Time Travel Paradox Detection and Timeline Optimization** is a C++ project that models historical events and their causal relationships using directed graphs.

The system detects causal cycles that may represent time-travel paradoxes and attempts to resolve them by finding the minimum-cost set of relationships that must be removed to make the timeline consistent.

The project also compares two optimization approaches: Exhaustive Search and Branch and Bound.

## 2. Problem Statement

Time-travel scenarios can introduce contradictions into a sequence of historical events. For example, an event may indirectly cause itself, creating a causal cycle.

The project represents these relationships as a directed graph:

- Vertices represent historical events.
- Directed edges represent causal dependencies or time-travel relationships.
- Cycles represent potential causal paradoxes.
- Edge modification costs represent the cost of changing or removing relationships.

The main optimization objective is to eliminate all directed cycles while minimizing the total repair cost.

Mathematically, the objective is:

\[
\min \sum_{e \in R} c(e)
\]

where:

- \(R\) is the set of removed edges.
- \(c(e)\) is the modification cost of edge \(e\).

The resulting graph must be acyclic.

## 3. Project Objectives

- Model historical events and causal dependencies using directed graphs.
- Detect causal cycles using Depth-First Search (DFS).
- Identify strongly connected components using Tarjan's algorithm.
- Analyze potential paradoxes.
- Find minimum-cost timeline repairs.
- Compare Exhaustive Search and Branch and Bound.
- Evaluate algorithm performance using different graph sizes.

## 4. Algorithms Used

### 4.1 Depth-First Search (DFS)

DFS is used to detect cycles in the directed graph.

The algorithm tracks the current traversal state of each vertex:

- 0: Not visited.
- 1: Currently being explored.
- 2: Fully explored.

If DFS encounters a vertex that is already being explored, a directed cycle has been detected.

**Time complexity:** \(O(V+E)\)

### 4.2 Tarjan's Strongly Connected Components Algorithm

Tarjan's algorithm identifies strongly connected components (SCCs).

A strongly connected component is a group of vertices where every vertex is reachable from every other vertex in that group.

These components help identify groups of events involved in cyclic relationships.

**Time complexity:** \(O(V+E)\)

### 4.3 Exhaustive Search

Exhaustive Search explores combinations of edge removals to find a minimum-cost solution.

It evaluates possible repair decisions and retains the least expensive solution that eliminates all cycles.

This approach provides a comparison baseline but becomes increasingly expensive as the number of edges grows.

**Worst-case time complexity:** Exponential, approximately \(O(2^E)\) search combinations, with additional graph-processing overhead.

### 4.4 Branch and Bound

Branch and Bound is the main optimization algorithm.

Instead of exploring every possible edge-removal combination, it uses cycle-based branching and lower-bound estimation to reduce the search space.

Its main steps are:

1. Detect a cycle in the current graph.
2. If no cycle exists, record the current solution if it has a lower cost.
3. Calculate a lower bound for the remaining repair cost using edge-disjoint cycles.
4. Prune the branch if it cannot improve the current best solution.
5. Generate branches by removing individual edges from the detected cycle.
6. Recursively evaluate the resulting graphs.

This process continues until the best repair solution is found.

The lower-bound pruning assumes nonnegative edge modification costs.

**Worst-case time complexity:** Exponential. Branch and Bound reduces the search space in favorable cases but does not eliminate the exponential worst case.

## 5. System Architecture

The project is organized into separate components:

| File | Responsibility |
|---|---|
| `Event.h` | Defines historical events |
| `Edge.h` | Defines causal relationships and their costs |
| `Graph.h` | Manages events, edges, and adjacency lists |
| `ParadoxDetector.h` | Detects directed cycles using DFS |
| `SCCDetector.h` | Identifies strongly connected components |
| `ParadoxAnalyzer.h` | Analyzes cyclic components for potential paradoxes |
| `Repair.h` | Defines possible repair operations |
| `TimelineOptimizer.h` | Implements Branch and Bound optimization |
| `ExhaustiveOptimizer.h` | Implements Exhaustive Search |
| `main.cpp` | Runs the main application |

## 6. Testing

The optimization algorithms were evaluated using dedicated graph test cases.

The test suite covers:

1. Independent cycles.
2. Overlapping cycles.
3. Global minimum repair selection.
4. Alternative repair combinations.
5. Multiple overlapping cycles.
6. Self-loops.
7. Disconnected graph components.
8. Parallel edges.

Each test verifies that the optimizer finds the expected minimum repair cost and that the resulting graph contains no directed cycles.

All eight optimization test scenarios passed.

## 7. Performance Evaluation

The performance benchmark compares Exhaustive Search with Branch and Bound using synthetic directed graphs.

Each reported execution time is the average of 100 runs.

| Events | Edges | Exhaustive Search (ms) | Branch and Bound (ms) |
|---:|---:|---:|---:|
| 5 | 5 | 0.0149 | 0.0165 |
| 8 | 10 | 0.4263 | 0.0644 |
| 10 | 14 | 1.5215 | 0.1471 |
| 12 | 16 | 2.1899 | 0.2018 |

Both algorithms found identical minimum repair costs for all benchmark graphs.

The results show that:

- Branch and Bound has slightly more overhead on the smallest graph.
- Its execution time is substantially lower on the larger tested graphs.
- At 12 vertices, Branch and Bound was approximately 10.85 times faster than Exhaustive Search.

These results apply to the tested synthetic graphs and should not be interpreted as a guarantee for all graph structures.

## 8. Compilation and Execution

### Requirements

- C++ compiler supporting C++17.
- GNU g++ recommended.

### Compile the main application

From the project root directory:

```bash
g++ -std=c++17 -Wall -Wextra src/main.cpp -o build/time_travel
```

### Run the application

```bash
./build/time_travel
```

### Compile and run an individual test

For example:

```bash
g++ -std=c++17 -Wall -Wextra tests/self_loop.cpp -o build/self_loop
./build/self_loop
```

### Run the performance benchmark

```bash
g++ -std=c++17 -O2 -Wall -Wextra tests/performance_benchmark.cpp -o build/performance_benchmark
./build/performance_benchmark
```

## 9. Limitations

- The current paradox analysis uses graph-cycle and relationship-type heuristics; a directed cycle does not necessarily prove a logical time-travel paradox.
- The optimizer currently focuses on removing edges rather than implementing every possible repair operation.
- Branch and Bound has exponential worst-case complexity.
- Performance experiments use relatively small synthetic graphs.
- The benchmark results may vary depending on the hardware and system load.

## 10. Future Improvements

- Introduce additional repair operations, such as modifying or delaying events.
- Develop more advanced logical rules for distinguishing actual paradoxes from ordinary causal cycles.
- Test larger and more diverse graph structures.
- Improve benchmark methodology with multiple trials and median execution times.
- Explore parallel processing for optimization.
- Generate alternative valid timelines.

## 11. Technologies

- **Language:** C++
- **Standard:** C++17
- **Graph representation:** Directed adjacency lists
- **Algorithms:** DFS, Tarjan's SCC, Exhaustive Search, Branch and Bound
- **Version control:** Git and GitHub

---

**Project:** Time Travel Paradox Detection and Timeline Optimization

**Focus:** Graph algorithms, cycle detection, combinatorial optimization, and algorithm performance evaluation.
