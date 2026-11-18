#include <iostream>

#include "../include/Graph.h"
#include "../include/ParadoxDetector.h"
#include "../include/TimelineOptimizer.h"

int main() {

    Graph timeline;

    // Create five events
    for (int i = 1; i <= 5; i++) {
        timeline.addEvent(
            Event(i, "Event " + std::to_string(i),
                  1900 + i * 20, "Unknown", 10.0)
        );
    }

    // First cycle: 1 -> 2 -> 3 -> 1
    timeline.addEdge(Edge(1, 2, RelationType::CAUSES, 1.0));
    timeline.addEdge(Edge(2, 3, RelationType::CAUSES, 4.0));
    timeline.addEdge(Edge(3, 1, RelationType::TIME_TRAVEL, 4.0));

    // Second cycle: 1 -> 2 -> 4 -> 1
    timeline.addEdge(Edge(2, 4, RelationType::CAUSES, 4.0));
    timeline.addEdge(Edge(4, 1, RelationType::TIME_TRAVEL, 4.0));

    // Third cycle: 1 -> 2 -> 5 -> 1
    timeline.addEdge(Edge(2, 5, RelationType::CAUSES, 4.0));
    timeline.addEdge(Edge(5, 1, RelationType::TIME_TRAVEL, 4.0));

    std::cout << "===== ORIGINAL GRAPH =====\n";
    timeline.displayGraph();

    // Find the optimal repairs
    TimelineOptimizer optimizer;

    std::vector<Repair> repairs =
        optimizer.findBestRepairs(timeline);

    double totalCost = 0.0;

    std::cout << "\n===== RECOMMENDED REPAIRS =====\n";

    for (const Repair& repair : repairs) {
        std::cout << repair.description
                  << " | Cost: " << repair.cost << "\n";

        timeline.deactivateEdge(repair.targetId);
        totalCost += repair.cost;
    }

    std::cout << "\nTotal repair cost: " << totalCost << "\n";

    // Verify the result
    ParadoxDetector detector;

    std::cout << "\n===== OPTIMIZED GRAPH =====\n";
    timeline.displayGraph();

    if (!detector.detectCycle(timeline)) {
        std::cout << "\nNo causal cycles detected!\n";
    } else {
        std::cout << "\nA cycle still exists!\n";
    }

    return 0;
}
