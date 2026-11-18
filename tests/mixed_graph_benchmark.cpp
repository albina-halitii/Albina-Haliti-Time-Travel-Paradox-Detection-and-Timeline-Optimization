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

    const int repetitions = 100;

    cout << fixed << setprecision(6);
    cout << "\n===== MIXED GRAPH BENCHMARK =====\n\n";

    cout << "Events | Edges | Baseline (ms) | SCC (ms) | Speedup\n";
    cout << "----------------------------------------------------------\n";

    // Test graphs with increasing numbers of events.
    vector<int> graphSizes = {12, 20, 30, 40};

    for (int size : graphSizes) {

        Graph graph;

        // Create all events.
        for (int i = 1; i <= size; i++) {
            graph.addEvent(
                Event(i, "Event " + to_string(i),
                      i * 10, "Location", 1.0)
            );
        }

        // First cyclic component: events 1, 2, 3.
        graph.addEdge(Edge(1, 2, RelationType::CAUSES, 5.0));
        graph.addEdge(Edge(2, 3, RelationType::CAUSES, 5.0));
        graph.addEdge(Edge(3, 1, RelationType::TIME_TRAVEL, 2.0));

        // Second cyclic component: events 6, 7, 8.
        graph.addEdge(Edge(6, 7, RelationType::CAUSES, 5.0));
        graph.addEdge(Edge(7, 8, RelationType::CAUSES, 5.0));
        graph.addEdge(Edge(8, 6, RelationType::TIME_TRAVEL, 3.0));

        // Acyclic chain connecting the two cyclic components.
        graph.addEdge(Edge(3, 4, RelationType::CAUSES, 1.0));
        graph.addEdge(Edge(4, 5, RelationType::CAUSES, 1.0));
        graph.addEdge(Edge(5, 6, RelationType::CAUSES, 1.0));

        // Additional acyclic events connected to the second component.
        for (int i = 8; i < size; i++) {
            graph.addEdge(
                Edge(i, i + 1, RelationType::CAUSES, 1.0)
            );
        }

        // Verify the SCC structure.
        SCCDetector sccDetector;
        const auto& components = sccDetector.findSCCs(graph);

        int cyclicComponents = 0;

        for (const auto& component : components) {
            if (component.size() > 1) {
                cyclicComponents++;
            }
        }

        cout << "\nNumber of SCCs: " << components.size() << '\n';
        cout << "Cyclic SCCs: " << cyclicComponents << '\n';

        if (cyclicComponents != 2) {
            cout << "ERROR: Expected exactly two cyclic SCCs.\n";
            return 1;
        }

        // Run both algorithms for correctness.
        TimelineOptimizerBaseline baseline;
        TimelineOptimizer optimized;

        vector<Repair> baselineRepairs =
            baseline.findBestRepairs(graph);

        vector<Repair> sccRepairs =
            optimized.findBestRepairs(graph);

        double baselineCost = calculateRepairCost(baselineRepairs);
        double sccCost = calculateRepairCost(sccRepairs);

        bool baselineValid = repairsAreValid(graph, baselineRepairs);
        bool sccValid = repairsAreValid(graph, sccRepairs);

        // Measure baseline.
        double baselineTotal = 0.0;

        for (int run = 0; run < repetitions; run++) {
            auto begin = high_resolution_clock::now();
            baseline.findBestRepairs(graph);
            auto end = high_resolution_clock::now();

            baselineTotal +=
                duration<double, milli>(end - begin).count();
        }

        double baselineAverage = baselineTotal / repetitions;

        // Measure SCC optimizer.
        double sccTotal = 0.0;

        for (int run = 0; run < repetitions; run++) {
            auto begin = high_resolution_clock::now();
            optimized.findBestRepairs(graph);
            auto end = high_resolution_clock::now();

            sccTotal +=
                duration<double, milli>(end - begin).count();
        }

        double sccAverage = sccTotal / repetitions;
        double speedup = baselineAverage / sccAverage;

        cout << "Events: " << size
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
        } else {
            cout << "CORRECTNESS: FAILED\n";
            return 1;
        }

        cout << "----------------------------------------------------------\n";
    }

    return 0;
}
