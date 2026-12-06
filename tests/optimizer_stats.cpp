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

    cout << "Events | Edges | Avg Time (ms) | Repair Cost | "
         << "Search Nodes | LB Calculations | Pruned | "
         << "Valid Solutions | Pruning Rate | Max Depth\n";

    cout << "-------------------------------------------------------------------------------------------------------------\n";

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

            auto start = steady_clock::now();

            vector<Repair> repairs =
                optimizer.findBestRepairs(graph);

            auto end = steady_clock::now();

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

        // Calculate lower-bound pruning percentage
        double pruningPercentage = 0.0;

        if (stats.searchNodes > 0) {
            pruningPercentage =
                (static_cast<double>(stats.prunedBranches) /
                 stats.searchNodes) * 100.0;
        }

        // Display results
        cout << size << "      | "
             << graph.getEdges().size() << "     | "
             << averageTime << "       | "
             << repairCost << "          | "
             << stats.searchNodes << "          | "
             << stats.lowerBoundCalculations << "             | "
             << stats.prunedBranches << "      | "
             << stats.validSolutionsFound << "               | "
             << pruningPercentage << "%       | "
             << stats.maximumDepth << '\n';
    }

    cout << "-------------------------------------------------------------------------------------------------------------\n";

    cout << "\n===== BENCHMARK COMPLETE =====\n";

    return 0;
}