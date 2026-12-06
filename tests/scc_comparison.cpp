
#include "../include/TimelineOptimizer.h"
#include "../include/TimelineOptimizerBaseline.h"
#include "../include/ParadoxDetector.h"

#include <iostream>
#include <chrono>
#include <vector>
#include <string>
#include <iomanip>
#include <cmath>

using namespace std;
using namespace std::chrono;

// Calculate the total cost of the selected repairs.
double calculateRepairCost(const vector<Repair>& repairs) {

    double totalCost = 0.0;

    for (const Repair& repair : repairs) {
        totalCost += repair.cost;
    }

    return totalCost;
}

// Check whether applying the repairs removes every cycle.
bool repairsAreValid(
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

    const int repetitions = 100;

    vector<int> graphSizes = {10, 20, 40, 80};

    cout << fixed << setprecision(6);

    cout << "\n===== SCC OPTIMIZATION COMPARISON =====\n\n";

    cout << "Events | Edges | Baseline (ms) | SCC (ms) | Speedup\n";
    cout << "----------------------------------------------------------\n";

    for (int size : graphSizes) {

        Graph graph;

        // Create events.
        for (int i = 1; i <= size; i++) {

            graph.addEvent(
                Event(i, "Event " + to_string(i),
                      i * 10, "Location", 1.0)
            );
        }

        // Create independent cycles of four events.
        for (int start = 1; start + 3 <= size; start += 4) {

            graph.addEdge(
                Edge(start, start + 1,
                     RelationType::CAUSES, 5.0)
            );

            graph.addEdge(
                Edge(start + 1, start + 2,
                     RelationType::CAUSES, 5.0)
            );

            graph.addEdge(
                Edge(start + 2, start + 3,
                     RelationType::CAUSES, 5.0)
            );

            graph.addEdge(
                Edge(start + 3, start,
                     RelationType::TIME_TRAVEL, 2.0)
            );
        }

        // Add one-way connections between cycles.
        for (int start = 1; start + 7 <= size; start += 4) {

            graph.addEdge(
                Edge(start + 3, start + 4,
                     RelationType::CAUSES, 3.0)
            );
        }

        // Run each optimizer once to collect correctness results.
        TimelineOptimizerBaseline baseline;
        TimelineOptimizer optimized;

        vector<Repair> baselineRepairs =
            baseline.findBestRepairs(graph);

        vector<Repair> sccRepairs =
            optimized.findBestRepairs(graph);

        double baselineCost =
            calculateRepairCost(baselineRepairs);

        double sccCost =
            calculateRepairCost(sccRepairs);

        bool baselineValid =
            repairsAreValid(graph, baselineRepairs);

        bool sccValid =
            repairsAreValid(graph, sccRepairs);

        // Measure original Branch and Bound.
        double baselineTotal = 0.0;

        for (int run = 0; run < repetitions; run++) {

            auto begin = high_resolution_clock::now();

            baseline.findBestRepairs(graph);

            auto end = high_resolution_clock::now();

            baselineTotal +=
                duration<double, milli>(end - begin).count();
        }

        double baselineAverage =
            baselineTotal / repetitions;

        // Measure SCC-based Branch and Bound.
        double sccTotal = 0.0;

        for (int run = 0; run < repetitions; run++) {

            auto begin = high_resolution_clock::now();

            optimized.findBestRepairs(graph);

            auto end = high_resolution_clock::now();

            sccTotal +=
                duration<double, milli>(end - begin).count();
        }

        double sccAverage =
            sccTotal / repetitions;

        double speedup =
            baselineAverage / sccAverage;

        cout << size << "      | "
             << graph.getEdges().size() << "     | "
             << baselineAverage << "      | "
             << sccAverage << "   | "
             << speedup << "x\n";

        cout << "Baseline repair cost: " << baselineCost << '\n';
        cout << "SCC repair cost:      " << sccCost << '\n';

        cout << "Baseline removes all cycles: "
             << (baselineValid ? "YES" : "NO") << '\n';

        cout << "SCC removes all cycles:      "
             << (sccValid ? "YES" : "NO") << '\n';

        bool sameCost = abs(baselineCost - sccCost) < 1e-9;

        if (sameCost && baselineValid && sccValid) {
            cout << "CORRECTNESS: PASSED\n";
        }
        else {
            cout << "CORRECTNESS: FAILED\n";
        }

        cout << "----------------------------------------------------------\n";
    }

    return 0;
}
