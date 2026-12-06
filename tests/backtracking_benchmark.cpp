#include "../include/TimelineOptimizer.h"

#include <iostream>
#include <chrono>
#include <vector>
#include <iomanip>

using namespace std;
using namespace std::chrono;

int main() {

    vector<int> graphSizes = {5, 8, 10, 12, 14, 16, 18, 20};

    const int warmupRuns = 20;
    const int repetitions = 1000;

    cout << "===== BACKTRACKING COMPARISON BENCHMARK =====\n\n";
    cout << "Warm-up runs: " << warmupRuns << '\n';
    cout << "Measured runs: " << repetitions << "\n\n";

    cout << fixed << setprecision(6);

    cout << "Events | Edges | Average Time (ms) | Repair Cost\n";
    cout << "-------------------------------------------------\n";

    for (int size : graphSizes) {

        Graph graph;

        // Create events
        for (int i = 1; i <= size; i++) {
            graph.addEvent(
                Event(i, "Event " + to_string(i),
                      i * 10, "Location", 1.0)
            );
        }

        // Create a cycle through all events
        for (int i = 1; i < size; i++) {
            graph.addEdge(
                Edge(i, i + 1, RelationType::CAUSES, 5.0)
            );
        }

        graph.addEdge(
            Edge(size, 1, RelationType::TIME_TRAVEL, 2.0)
        );

        // Add extra edges to increase graph density
        if (size >= 8) {
            graph.addEdge(Edge(1, 3, RelationType::CAUSES, 4.0));
            graph.addEdge(Edge(3, 5, RelationType::CAUSES, 3.0));
        }

        if (size >= 10) {
            graph.addEdge(Edge(2, 5, RelationType::CAUSES, 6.0));
            graph.addEdge(Edge(5, 1, RelationType::TIME_TRAVEL, 1.0));
        }

        TimelineOptimizer optimizer;

        // Warm-up: execute without including these runs in timing
        for (int run = 0; run < warmupRuns; run++) {
            optimizer.findBestRepairs(graph);
        }

        double totalTime = 0.0;
        double repairCost = 0.0;

        // Measured runs
        for (int run = 0; run < repetitions; run++) {

            auto start = steady_clock::now();

            vector<Repair> repairs =
                optimizer.findBestRepairs(graph);

            auto end = steady_clock::now();

            totalTime +=
                duration<double, milli>(end - start).count();

            if (run == 0) {
                for (const Repair& repair : repairs) {
                    repairCost += repair.cost;
                }
            }
        }

        double averageTime = totalTime / repetitions;

        cout << size << "      | "
             << graph.getEdges().size() << "     | "
             << averageTime << "          | "
             << repairCost << '\n';
    }

    return 0;
}
