#include <iostream>

#include "../include/Graph.h"
#include "../include/ParadoxDetector.h"
#include "../include/TimelineOptimizer.h"

int main() {

    Graph timeline;

    // Create four historical events
    timeline.addEvent(Event(1, "Event A", 1900, "London", 10.0));
    timeline.addEvent(Event(2, "Event B", 1920, "Paris", 10.0));
    timeline.addEvent(Event(3, "Event C", 1940, "Rome", 10.0));
    timeline.addEvent(Event(4, "Event D", 1960, "Berlin", 10.0));

    // Add edges
    timeline.addEdge(Edge(1, 2, RelationType::CAUSES, 5.0));
    timeline.addEdge(Edge(2, 3, RelationType::CAUSES, 4.0));
    timeline.addEdge(Edge(3, 1, RelationType::TIME_TRAVEL, 3.0));

    timeline.addEdge(Edge(2, 4, RelationType::CAUSES, 2.0));
    timeline.addEdge(Edge(4, 1, RelationType::TIME_TRAVEL, 6.0));

    std::cout << "===== ORIGINAL GRAPH =====\n";
    timeline.displayGraph();

    // Detect cycles
    ParadoxDetector detector;

    if (detector.detectCycle(timeline)) {
        std::cout << "\nCycles detected!\n";
    }

    // Find optimal repairs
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

    // Verify the optimized graph
    std::cout << "\n===== OPTIMIZED GRAPH =====\n";
    timeline.displayGraph();

    if (!detector.detectCycle(timeline)) {
        std::cout << "\nNo causal cycles detected!\n";
    } else {
        std::cout << "\nA cycle still exists!\n";
    }

    return 0;
}
