
#include "../include/TimelineOptimizer.h"

#include <iostream>
#include <chrono>
#include <vector>
#include <iomanip>

using namespace std;
using namespace std::chrono;

// Build the benchmark graph
Graph createBenchmarkGraph(int size) {

    Graph graph;

    // Add events
    for (int i = 1; i <= size; i++) {

        graph.addEvent(
            Event(
                i,
                "Event " + to_string(i),
                i * 10,
                "Location",
                1.0
            )
        );
    }

    // Add chain edges
    for (int i = 1; i < size; i++) {

        graph.addEdge(
            Edge(i, i + 1, RelationType::CAUSES, 5.0)
        );
    }

    // Add closing edge to create a cycle
    graph.addEdge(
        Edge(size, 1, RelationType::TIME_TRAVEL, 2.0)
    );

    // Add extra edges for larger graphs
    if (size >= 8) {

        graph.addEdge(
            Edge(1, 3, RelationType::CAUSES, 4.0)
        );

        graph.addEdge(
            Edge(3, 5, RelationType::CAUSES, 3.0)
        );
    }

    if (size >= 10) {

        graph.addEdge(
            Edge(2, 5, RelationType::CAUSES, 6.0)
        );

        graph.addEdge(
            Edge(5, 1, RelationType::TIME_TRAVEL, 1.0)
        );
    }

    return graph;
}

int main() {

    const vector<int> graphSizes = {
        5, 8, 10, 12, 14, 16, 18, 20
    };

    const int warmupRuns = 20;
    const int measuredRuns = 1000;

    cout << fixed << setprecision(6);

    cout << "\n===== OPTIMIZER INTERNAL STATISTICS =====\n";

    cout << "Warm-up runs: " << warmupRuns << '\n';
    cout << "Measured runs: " << measuredRuns << "\n\n";

    for (int size : graphSizes) {

        Graph graph = createBenchmarkGraph(size);

        TimelineOptimizer optimizer;

        double totalTime = 0.0;
        double repairCost = 0.0;

        OptimizationStats stats;

        // Warm-up runs
        for (int i = 0; i < warmupRuns; i++) {

            optimizer.findBestRepairs(graph);
        }

        // Measured runs
        for (int i = 0; i < measuredRuns; i++) {

            auto start = high_resolution_clock::now();

            vector<Repair> repairs =
                optimizer.findBestRepairs(graph);

            auto end = high_resolution_clock::now();

            double elapsedTime =
                duration<double, milli>(end - start).count();

            totalTime += elapsedTime;

            // Capture statistics from the first measured run
            if (i == 0) {

                stats = optimizer.getStats();

                repairCost = 0.0;

                for (const Repair& repair : repairs) {
                    repairCost += repair.cost;
                }
            }
        }

        double averageTime = totalTime / measuredRuns;

        cout << size << " events: "
             << averageTime << " ms, "
             << "cost " << repairCost << ", "
             << "nodes " << stats.searchNodes << ", "
             << "LB " << stats.lowerBoundCalculations << ", "
             << "LB time " << stats.lowerBoundTimeMs << " ms, "
             << "pruned " << stats.prunedBranches << ", "
             << "depth " << stats.maximumDepth
             << '\n';
    }

    cout << "\n===== BENCHMARK COMPLETE =====\n";

    return 0;
}
