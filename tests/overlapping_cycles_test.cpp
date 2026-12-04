#include "Graph.h"
#include "SCCDetector.h"
#include "TimelineOptimizer.h"
#include "ParadoxDetector.h"

#include <iostream>
#include <vector>

int main() {

    Graph graph;

    // ==========================================
    // CREATE THREE EVENTS
    // ==========================================

    graph.addEvent(Event(1, "Event 1", 1900, "London", 1.0));
    graph.addEvent(Event(2, "Event 2", 1920, "Paris", 1.0));
    graph.addEvent(Event(3, "Event 3", 1940, "Berlin", 1.0));


    // ==========================================
    // CREATE SIX DIRECTED EDGES
    // Every pair has edges in both directions.
    // ==========================================

    graph.addEdge(Edge(1, 2, RelationType::TIME_TRAVEL, 1.0));
    graph.addEdge(Edge(2, 1, RelationType::TIME_TRAVEL, 1.0));

    graph.addEdge(Edge(1, 3, RelationType::TIME_TRAVEL, 1.0));
    graph.addEdge(Edge(3, 1, RelationType::TIME_TRAVEL, 1.0));

    graph.addEdge(Edge(2, 3, RelationType::TIME_TRAVEL, 1.0));
    graph.addEdge(Edge(3, 2, RelationType::TIME_TRAVEL, 1.0));


    // ==========================================
    // VERIFY STRONGLY CONNECTED COMPONENTS
    // ==========================================

    std::cout << "===== SCC VERIFICATION =====\n";

    SCCDetector sccDetector;

    const auto& components = sccDetector.findSCCs(graph);

    std::cout << "Number of SCCs: "
              << components.size() << '\n';

    for (const auto& component : components) {

        std::cout << "SCC: { ";

        for (int eventId : component) {
            std::cout << eventId << " ";
        }

        std::cout << "}\n";
    }


    // ==========================================
    // FIND ALTERNATIVE OPTIMAL REPAIRS
    // ==========================================

    std::cout << "\n===== OVERLAPPING CYCLES TEST =====\n";

    TimelineOptimizer optimizer;

    const auto alternatives =
        optimizer.findAlternativeRepairs(graph, 10);

    std::cout << "Number of optimal alternatives found: "
              << alternatives.size() << '\n';


    // ==========================================
    // VERIFY EACH ALTERNATIVE
    // ==========================================

    bool allValid = true;
    bool allHaveExpectedCost = true;

    for (std::size_t i = 0; i < alternatives.size(); i++) {

        double totalCost = 0.0;

        Graph repairedGraph = graph;

        std::cout << "\nAlternative " << i + 1 << ":\n";

        for (const Repair& repair : alternatives[i]) {

            std::cout << "- " << repair.description
                      << " | Cost: " << repair.cost << '\n';

            totalCost += repair.cost;

            repairedGraph.deactivateEdge(repair.targetId);
        }

        ParadoxDetector detector;

        bool hasCycle = detector.detectCycle(repairedGraph);

        std::cout << "Number of removed edges: "
                  << alternatives[i].size() << '\n';

        std::cout << "Total cost: "
                  << totalCost << '\n';

        std::cout << "Cycle-free: "
                  << (hasCycle ? "NO" : "YES") << '\n';

        if (hasCycle) {
            allValid = false;
        }

        if (totalCost != 3.0 || alternatives[i].size() != 3) {
            allHaveExpectedCost = false;
        }
    }


    // ==========================================
    // FINAL TEST RESULT
    // ==========================================

    std::cout << "\n===== TEST RESULT =====\n";

    bool oneSCC = components.size() == 1;

    bool sixAlternatives = alternatives.size() == 6;

    std::cout << "Single strongly connected component: "
              << (oneSCC ? "PASS" : "FAIL") << '\n';

    std::cout << "Six optimal alternatives found: "
              << (sixAlternatives ? "PASS" : "FAIL") << '\n';

    std::cout << "Every alternative has cost 3: "
              << (allHaveExpectedCost ? "PASS" : "FAIL") << '\n';

    std::cout << "Every repaired graph is cycle-free: "
              << (allValid ? "PASS" : "FAIL") << '\n';

    if (oneSCC && sixAlternatives &&
        allHaveExpectedCost && allValid) {

        std::cout << "\nOVERALL RESULT: ALL TESTS PASSED\n";

    } else {

        std::cout << "\nOVERALL RESULT: TEST FAILED\n";
    }

    return 0;
}
