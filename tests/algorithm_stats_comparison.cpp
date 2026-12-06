
#include "../include/TimelineOptimizer.h"
#include "../include/ExhaustiveOptimizer.h"

#include <iostream>
#include <vector>
#include <iomanip>
#include <cmath>
#include <chrono>

using namespace std;
using namespace std::chrono;

const double EPSILON = 1e-9;

// Calculate the total cost of a repair.
double calculateRepairCost(const vector<Repair>& repairs) {
    double totalCost = 0.0;

    for (const Repair& repair : repairs) {
        totalCost += repair.cost;
    }

    return totalCost;
}

// Verify that a repaired graph contains no directed cycles.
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

// Generate test graphs of increasing size.
Graph createTestGraph(int size) {
    Graph graph;

    // Create events.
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

    // Create a cycle through all events.
    for (int i = 1; i < size; i++) {
        graph.addEdge(
            Edge(i, i + 1, RelationType::CAUSES, 5.0)
        );
    }

    graph.addEdge(
        Edge(size, 1, RelationType::TIME_TRAVEL, 2.0)
    );

    // Increase graph density.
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

// Calculate the percentage of visited search states
// that were eliminated by pruning.
double calculatePruningRate(
    size_t searchNodes,
    size_t prunedBranches
) {
    if (searchNodes == 0) {
        return 0.0;
    }

    return 100.0 * prunedBranches / searchNodes;
}

int main() {

    vector<int> graphSizes = {5, 8, 10, 12};

    cout << fixed << setprecision(4);

    cout << "================================================\n";
    cout << " ALGORITHM PERFORMANCE COMPARISON\n";
    cout << "================================================\n\n";

    for (int size : graphSizes) {

        Graph graph = createTestGraph(size);

        cout << "================================================\n";
        cout << "GRAPH: " << size << " EVENTS, "
             << graph.getEdges().size() << " EDGES\n";
        cout << "================================================\n\n";

        // ==========================================
        // EXHAUSTIVE SEARCH
        // ==========================================

        ExhaustiveOptimizer exhaustive;

        auto exhaustiveStart = steady_clock::now();

        vector<Repair> exhaustiveRepairs =
            exhaustive.findBestRepairs(graph);

        auto exhaustiveEnd = steady_clock::now();

        double exhaustiveTime =
            duration<double, milli>(
                exhaustiveEnd - exhaustiveStart
            ).count();

        ExhaustiveOptimizationStats exhaustiveStats =
            exhaustive.getStats();

        double exhaustiveCost =
            calculateRepairCost(exhaustiveRepairs);

        bool exhaustiveValid =
            isCycleFreeAfterRepair(graph, exhaustiveRepairs);

        double exhaustivePruningRate =
            calculatePruningRate(
                exhaustiveStats.searchNodes,
                exhaustiveStats.prunedBranches
            );

        // ==========================================
        // BRANCH AND BOUND
        // ==========================================

        TimelineOptimizer branchAndBound;

        auto bbStart = steady_clock::now();

        vector<Repair> bbRepairs =
            branchAndBound.findBestRepairs(graph);

        auto bbEnd = steady_clock::now();

        double bbTime =
            duration<double, milli>(
                bbEnd - bbStart
            ).count();

        OptimizationStats bbStats =
            branchAndBound.getStats();

        double bbCost =
            calculateRepairCost(bbRepairs);

        bool bbValid =
            isCycleFreeAfterRepair(graph, bbRepairs);

        double bbPruningRate =
            calculatePruningRate(
                bbStats.searchNodes,
                bbStats.prunedBranches
            );

        // ==========================================
        // CORRECTNESS COMPARISON
        // ==========================================

        bool sameCost =
            abs(exhaustiveCost - bbCost) <= EPSILON;

        bool bothValid =
            exhaustiveValid && bbValid;

        // ==========================================
        // RESULTS
        // ==========================================

        cout << "EXHAUSTIVE SEARCH\n";
        cout << "-----------------------------------------------\n";

        cout << "Search states visited:       "
             << exhaustiveStats.searchNodes << '\n';

        cout << "Valid solutions found:       "
             << exhaustiveStats.validSolutionsFound << '\n';

        cout << "Pruned branches:             "
             << exhaustiveStats.prunedBranches << '\n';

        cout << "Pruned / visited states:     "
             << exhaustivePruningRate << "%\n";

        cout << "Execution time:              "
             << exhaustiveTime << " ms\n";

        cout << "Minimum repair cost:         "
             << exhaustiveCost << '\n';

        cout << "Repaired graph cycle-free:   "
             << (exhaustiveValid ? "YES" : "NO") << "\n\n";


        cout << "BRANCH AND BOUND\n";
        cout << "-----------------------------------------------\n";

        cout << "Unique search states visited: "
             << bbStats.searchNodes << '\n';

        cout << "Valid solutions found:        "
             << bbStats.validSolutionsFound << '\n';

        cout << "Lower-bound calculations:     "
             << bbStats.lowerBoundCalculations << '\n';

        cout << "Lower-bound time:              "
             << bbStats.lowerBoundTimeMs << " ms\n";

        cout << "Pruned branches:               "
             << bbStats.prunedBranches << '\n';

        cout << "Pruned / visited states:       "
             << bbPruningRate << "%\n";

        cout << "Maximum search depth:          "
             << bbStats.maximumDepth << '\n';

        cout << "Execution time:                "
             << bbTime << " ms\n";

        cout << "Minimum repair cost:           "
             << bbCost << '\n';

        cout << "Repaired graph cycle-free:     "
             << (bbValid ? "YES" : "NO") << "\n\n";


        cout << "CORRECTNESS VERIFICATION\n";
        cout << "-----------------------------------------------\n";

        cout << "Both repaired graphs valid:    "
             << (bothValid ? "YES" : "NO") << '\n';

        cout << "Minimum costs match:           "
             << (sameCost ? "YES" : "NO") << '\n';

        if (bothValid && sameCost) {
            cout << "RESULT: PASS\n";
        } else {
            cout << "RESULT: FAIL\n";
        }

        cout << '\n';
    }

    return 0;
}
