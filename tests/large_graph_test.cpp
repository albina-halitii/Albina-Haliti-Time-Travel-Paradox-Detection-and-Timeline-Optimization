
#include "../include/Graph.h"
#include "../include/TimelineOptimizer.h"

#include <iostream>
#include <chrono>
#include <vector>
#include <random>
#include <iomanip>

using namespace std;
using namespace std::chrono;

Graph generateGraph(int numberOfEvents, int extraEdges) {
    Graph graph;

    // Create events.
    for (int i = 1; i <= numberOfEvents; i++) {
        Event event(
            i,
            "Event " + to_string(i),
            i * 10,
            "Location " + to_string(i),
            1.0 + (i % 10)
        );

        graph.addEvent(event);
    }

    // Create a forward chain.
    for (int i = 1; i < numberOfEvents; i++) {
        Edge edge(
            i,
            i + 1,
            RelationType::CAUSES,
            5.0
        );

        graph.addEdge(edge);
    }

    // Add reproducible relationships that introduce cycles.
    mt19937 generator(42);

    uniform_int_distribution<int> nodeDistribution(
        1, numberOfEvents
    );

    for (int i = 0; i < extraEdges; i++) {
        int source = nodeDistribution(generator);
        int destination = nodeDistribution(generator);

        if (source == destination) {
            destination = (destination % numberOfEvents) + 1;
        }

        Edge edge(
            source,
            destination,
            RelationType::TIME_TRAVEL,
            1.0 + (i % 10)
        );

        graph.addEdge(edge);
    }

    return graph;
}

int main() {
    vector<int> graphSizes = {50};

    cout << fixed << setprecision(4);

    cout << "\nLARGE GRAPH SCALABILITY TEST\n";
    cout << "============================================\n";

    for (int size : graphSizes) {
        Graph graph = generateGraph(size, size);

        TimelineOptimizer optimizer;

        auto start = steady_clock::now();

        vector<vector<Repair>> solutions =
            optimizer.findAlternativeRepairs(graph, 1);

        auto end = steady_clock::now();

        double elapsedTime =
            duration<double, milli>(end - start).count();

        const OptimizationStats& stats =
            optimizer.getStats();

        cout << "\nGraph with " << size << " events\n";
        cout << "--------------------------------------------\n";

        cout << "Events: "
             << graph.getEvents().size() << "\n";

        cout << "Edges: "
             << graph.getEdges().size() << "\n";

        cout << "Execution time: "
             << elapsedTime << " ms\n";

        cout << "Search nodes: "
             << stats.searchNodes << "\n";

        cout << "Lower bound calculations: "
             << stats.lowerBoundCalculations << "\n";

        cout << "Pruned branches: "
             << stats.prunedBranches << "\n";

        cout << "Maximum depth: "
             << stats.maximumDepth << "\n";

        cout << "Valid solutions reached: "
             << stats.validSolutionsFound << "\n";

        cout << "Solutions returned: "
             << solutions.size() << "\n";

        if (!solutions.empty()) {
            double totalCost = 0.0;

            for (const Repair& repair : solutions[0]) {
                totalCost += repair.cost;
            }

            cout << "Repair cost: "
                 << totalCost << "\n";
        } else {
            cout << "No repair solution returned.\n";
        }

        cout << "============================================\n";
    }

    return 0;
}
