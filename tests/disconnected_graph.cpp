
#include "../include/TimelineOptimizer.h"
#include "../include/ParadoxDetector.h"

#include <iostream>
#include <vector>

using namespace std;

int main() {

    Graph graph;

    // Create six events in two disconnected components
    for (int i = 1; i <= 6; i++) {
        graph.addEvent(
            Event(i, "Event " + to_string(i), 1900 + i, "London", 1.0)
        );
    }

    // Component 1: 1 -> 2 -> 3 -> 1
    graph.addEdge(Edge(1, 2, RelationType::CAUSES, 5.0));
    graph.addEdge(Edge(2, 3, RelationType::CAUSES, 3.0));
    graph.addEdge(Edge(3, 1, RelationType::TIME_TRAVEL, 2.0));

    // Component 2: 4 -> 5 -> 6 -> 4
    graph.addEdge(Edge(4, 5, RelationType::CAUSES, 4.0));
    graph.addEdge(Edge(5, 6, RelationType::CAUSES, 6.0));
    graph.addEdge(Edge(6, 4, RelationType::TIME_TRAVEL, 1.0));

    cout << "=== DISCONNECTED GRAPH TEST ===" << endl;

    // Find the minimum-cost repairs
    TimelineOptimizer optimizer;

    vector<Repair> repairs = optimizer.findBestRepairs(graph);

    double totalCost = 0.0;

    cout << "\nRecommended repairs:" << endl;

    for (const Repair& repair : repairs) {
        cout << repair.description
             << " | Cost: " << repair.cost << endl;

        totalCost += repair.cost;
    }

    // Apply the repairs
    for (const Repair& repair : repairs) {
        graph.deactivateEdge(repair.targetId);
    }

    cout << "\nTotal repair cost: " << totalCost << endl;

    // Verify that no cycles remain
    ParadoxDetector detector;

    if (!detector.detectCycle(graph)) {
        cout << "SUCCESS: No cycles remain." << endl;
    }
    else {
        cout << "ERROR: A cycle still exists!" << endl;
        return 1;
    }

    // Expected:
    // Remove 3 -> 1 (cost 2)
    // Remove 6 -> 4 (cost 1)
    // Total cost = 3

    if (repairs.size() == 2 && totalCost == 3.0) {
        cout << "TEST PASSED: Disconnected components repaired correctly." << endl;
    }
    else {
        cout << "TEST FAILED: Unexpected repair solution." << endl;
        return 1;
    }

    return 0;
}
