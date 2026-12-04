#include "Graph.h"
#include "TimelineOptimizer.h"
#include "ParadoxDetector.h"

#include <iostream>
#include <vector>

int main() {

    Graph graph;

    // First cyclic component: Events 1 and 2.
    graph.addEvent(Event(1, "Event 1", 1900, "London", 1.0));
    graph.addEvent(Event(2, "Event 2", 1920, "London", 1.0));

    // Second cyclic component: Events 3 and 4.
    graph.addEvent(Event(3, "Event 3", 1950, "Paris", 1.0));
    graph.addEvent(Event(4, "Event 4", 1970, "Paris", 1.0));

    // First cycle: 1 -> 2 -> 1.
    graph.addEdge(Edge(1, 2, RelationType::TIME_TRAVEL, 1.0));
    graph.addEdge(Edge(2, 1, RelationType::TIME_TRAVEL, 1.0));

    // Second cycle: 3 -> 4 -> 3.
    graph.addEdge(Edge(3, 4, RelationType::TIME_TRAVEL, 1.0));
    graph.addEdge(Edge(4, 3, RelationType::TIME_TRAVEL, 1.0));

    std::cout << "===== ALTERNATIVE REPAIR TEST =====\n";

    TimelineOptimizer optimizer;

    const auto alternatives =
        optimizer.findAlternativeRepairs(graph, 10);

    std::cout << "\nNumber of optimal alternatives found: "
              << alternatives.size() << '\n';

    for (std::size_t i = 0; i < alternatives.size(); i++) {

        double totalCost = 0.0;

        std::cout << "\nAlternative " << i + 1 << ":\n";

        Graph repairedGraph = graph;

        for (const Repair& repair : alternatives[i]) {

            std::cout << "- " << repair.description
                      << " | Cost: " << repair.cost << '\n';

            totalCost += repair.cost;

            repairedGraph.deactivateEdge(repair.targetId);
        }

        ParadoxDetector detector;

        bool hasCycle = detector.detectCycle(repairedGraph);

        std::cout << "Total cost: " << totalCost << '\n';

        std::cout << "Cycle-free: "
                  << (hasCycle ? "NO" : "YES") << '\n';
    }

    return 0;
}
