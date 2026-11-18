#include "../include/TimelineOptimizer.h"
#include "../include/TimelineOptimizerBaseline.h"
#include "../include/ParadoxDetector.h"
#include "../include/SCCDetector.h"

#include <iostream>
#include <chrono>
#include <vector>
#include <string>
#include <iomanip>
#include <cmath>

using namespace std;
using namespace std::chrono;

double calculateRepairCost(const vector<Repair>& repairs) {
    double total = 0.0;

    for (const Repair& repair : repairs) {
        total += repair.cost;
    }

    return total;
}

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

    vector<int> cycleCounts = {3, 4, 5, 6, 7, 8};

    const int repetitions = 100;

    cout << fixed << setprecision(6);

    cout << "\n===== OVERLAPPING SCC BENCHMARK =====\n\n";

    cout << "Cycles | Events | Edges | Baseline (ms) | SCC (ms) | Speedup\n";
    cout << "---------------------------------------------------------------\n";

    for (int cycleCount : cycleCounts) {

        Graph graph;

        int numberOfEvents = cycleCount + 2;

        // Create all events.
        for (int i = 1; i <= numberOfEvents; i++) {
            graph.addEvent(
                Event(i, "Event " + to_string(i),
                      i * 10, "Location", 1.0)
            );
        }

        // One shared edge used by every cycle.
        graph.addEdge(
            Edge(1, 2, RelationType::CAUSES, 12.0)
        );

        // Create overlapping cycles:
        //
        // 1 -> 2 -> 3 -> 1
        // 1 -> 2 -> 4 -> 1
        // 1 -> 2 -> 5 -> 1
        // ...
        //
        // Every cycle shares edge 1 -> 2.

        for (int i = 3; i <= numberOfEvents; i++) {

            graph.addEdge(
                Edge(2, i, RelationType::CAUSES, 1.0)
            );

            graph.addEdge(
                Edge(i, 1, RelationType::CAUSES, 1.0)
            );
        }

        // Verify that the entire graph is one SCC.
        SCCDetector sccDetector;

        const auto& components = sccDetector.findSCCs(graph);

        cout << "\nNumber of SCCs: " << components.size() << '\n';

        if (components.size() != 1 ||
            components[0].size() != static_cast<size_t>(numberOfEvents)) {

            cout << "ERROR: Expected one large SCC.\n";
            return 1;
        }

        // Run both algorithms for correctness.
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

        // Measure baseline algorithm.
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

        // Measure SCC-based algorithm.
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

        double speedup = baselineAverage / sccAverage;

        cout << "Cycles: " << cycleCount
             << " | Events: " << numberOfEvents
             << " | Edges: " << graph.getEdges().size() << '\n';

        cout << "Baseline: " << baselineAverage << " ms\n";
        cout << "SCC:      " << sccAverage << " ms\n";
        cout << "Speedup:  " << speedup << "x\n";

        cout << "Baseline repair cost: " << baselineCost << '\n';
        cout << "SCC repair cost:      " << sccCost << '\n';

        cout << "Baseline valid: "
             << (baselineValid ? "YES" : "NO") << '\n';

        cout << "SCC valid: "
             << (sccValid ? "YES" : "NO") << '\n';

        bool sameCost = abs(baselineCost - sccCost) < 1e-9;

        if (sameCost && baselineValid && sccValid) {
            cout << "CORRECTNESS: PASSED\n";
        }
        else {
            cout << "CORRECTNESS: FAILED\n";
            return 1;
        }

        cout << "---------------------------------------------------------------\n";
    }

    return 0;
}
