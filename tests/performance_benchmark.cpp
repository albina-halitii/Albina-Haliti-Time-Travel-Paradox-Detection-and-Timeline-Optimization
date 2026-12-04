
#include "../include/TimelineOptimizer.h"
#include "../include/ExhaustiveOptimizer.h"

#include <iostream>
#include <chrono>
#include <vector>
#include <cmath>

using namespace std;
using namespace std::chrono;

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

int main() {
    vector<int> graphSizes = {5, 8, 10, 12};
    const int repetitions = 100;

    cout << "===== PERFORMANCE BENCHMARK =====\n\n";

    cout << "Events | Edges | Exhaustive (ms) | Branch and Bound (ms)\n";
    cout << "----------------------------------------------------------\n";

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

        // Measure Exhaustive Search
        ExhaustiveOptimizer exhaustive;
        double exhaustiveTotalTime = 0.0;
        vector<Repair> exhaustiveRepairs;

        for (int run = 0; run < repetitions; run++) {
            auto start = steady_clock::now();

            vector<Repair> repairs =
                exhaustive.findBestRepairs(graph);

            auto end = steady_clock::now();

            exhaustiveTotalTime +=
                duration<double, milli>(end - start).count();

            if (run == 0) {
                exhaustiveRepairs = repairs;
            }
        }

        double exhaustiveAverageTime =
            exhaustiveTotalTime / repetitions;

        // Measure Branch and Bound
        TimelineOptimizer branchAndBound;
        double bbTotalTime = 0.0;
        vector<Repair> bbRepairs;

        for (int run = 0; run < repetitions; run++) {
            auto start = steady_clock::now();

            vector<Repair> repairs =
                branchAndBound.findBestRepairs(graph);

            auto end = steady_clock::now();

            bbTotalTime +=
                duration<double, milli>(end - start).count();

            if (run == 0) {
                bbRepairs = repairs;
            }
        }

        double bbAverageTime = bbTotalTime / repetitions;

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

        // Display results
        cout << size << "      | "
             << graph.getEdges().size() << "     | "
             << exhaustiveAverageTime << "          | "
             << bbAverageTime << '\n';

        cout << "Exhaustive repair cost: " << exhaustiveCost
             << " | Cycle-free: "
             << (exhaustiveValid ? "YES" : "NO") << '\n';

        cout << "Branch-and-Bound repair cost: " << bbCost
             << " | Cycle-free: "
             << (bbValid ? "YES" : "NO") << '\n';

        if (exhaustiveValid && bbValid && sameCost) {
            cout << "RESULT: PASS - Both algorithms found "
                    "valid minimum-cost repairs.\n";
        } else {
            cout << "RESULT: FAIL - Check algorithm correctness.\n";
        }

        cout << "----------------------------------------------------------\n";
    }

    return 0;
}
