
#include "../include/TimelineOptimizer.h"
#include "../include/ExhaustiveOptimizer.h"

#include <iostream>
#include <vector>
#include <iomanip>
#include <cmath>

using namespace std;

const double EPSILON = 1e-9;

double calculateRepairCost(const vector<Repair>& repairs) {
    double totalCost = 0.0;

    for (const Repair& repair : repairs) {
        totalCost += repair.cost;
    }

    return totalCost;
}

bool isCycleFreeAfterRepair(
    const Graph& originalGraph,
    const vector<Repair>& repairs
) {
    Graph repairedGraph = originalGraph;

    for (const Repair& repair : repairs) {
        repairedGraph.deactivateEdge(repair.targetId);
    }

    ParadoxDetector detector;
    return !detector.detectCycle(repairedGraph);
}

Graph createTestGraph(int size) {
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

    return graph;
}

int main() {
    vector<int> graphSizes = {5, 8, 10, 12};

    cout << fixed << setprecision(2);

    cout << "===== ALGORITHM SEARCH STATISTICS COMPARISON =====\n\n";

    for (int size : graphSizes) {
        Graph graph = createTestGraph(size);

        // Run Exhaustive Search
        ExhaustiveOptimizer exhaustive;

        vector<Repair> exhaustiveRepairs =
            exhaustive.findBestRepairs(graph);

        ExhaustiveOptimizationStats exhaustiveStats =
            exhaustive.getStats();

        // Run Branch and Bound
        TimelineOptimizer branchAndBound;

        vector<Repair> bbRepairs =
            branchAndBound.findBestRepairs(graph);

        OptimizationStats bbStats =
            branchAndBound.getStats();

        // Calculate repair costs
        double exhaustiveCost =
            calculateRepairCost(exhaustiveRepairs);

        double bbCost =
            calculateRepairCost(bbRepairs);

        // Verify correctness
        bool exhaustiveValid =
            isCycleFreeAfterRepair(graph, exhaustiveRepairs);

        bool bbValid =
            isCycleFreeAfterRepair(graph, bbRepairs);

        bool sameCost =
            abs(exhaustiveCost - bbCost) <= EPSILON;

        // Calculate pruning rates
        double exhaustivePruningRate = 0.0;
        double bbPruningRate = 0.0;

        if (exhaustiveStats.searchNodes > 0) {
            exhaustivePruningRate =
                100.0 * exhaustiveStats.prunedBranches /
                exhaustiveStats.searchNodes;
        }

        if (bbStats.searchNodes > 0) {
            bbPruningRate =
                100.0 * bbStats.prunedBranches /
                bbStats.searchNodes;
        }

        cout << "===============================================\n";
        cout << "GRAPH: " << size << " EVENTS, "
             << graph.getEdges().size() << " EDGES\n";
        cout << "===============================================\n\n";

        cout << "EXHAUSTIVE SEARCH\n";
        cout << "Search nodes:          "
             << exhaustiveStats.searchNodes << '\n';
        cout << "Valid solutions found: "
             << exhaustiveStats.validSolutionsFound << '\n';
        cout << "Pruned branches:       "
             << exhaustiveStats.prunedBranches << '\n';
        cout << "Pruning rate:          "
             << exhaustivePruningRate << "%\n";
        cout << "Repair cost:           "
             << exhaustiveCost << '\n';
        cout << "Cycle-free:            "
             << (exhaustiveValid ? "YES" : "NO") << "\n\n";

        cout << "BRANCH AND BOUND\n";
        cout << "Search nodes:          "
             << bbStats.searchNodes << '\n';
        cout << "Valid solutions found: "
             << bbStats.validSolutionsFound << '\n';
        cout << "Lower bound calculations: "
             << bbStats.lowerBoundCalculations << '\n';
        cout << "Lower bound time (ms): "
             << bbStats.lowerBoundTimeMs << '\n';
        cout << "Pruned branches:       "
             << bbStats.prunedBranches << '\n';
        cout << "Pruning rate:          "
             << bbPruningRate << "%\n";
        cout << "Maximum search depth:  "
             << bbStats.maximumDepth << '\n';
        cout << "Repair cost:           "
             << bbCost << '\n';
        cout << "Cycle-free:            "
             << (bbValid ? "YES" : "NO") << "\n\n";

        if (exhaustiveValid && bbValid && sameCost) {
            cout << "RESULT: PASS - Both algorithms found "
                    "valid minimum-cost repairs.\n";
        } else {
            cout << "RESULT: FAIL - Check algorithm correctness.\n";
        }

        cout << '\n';
    }

    return 0;
}
