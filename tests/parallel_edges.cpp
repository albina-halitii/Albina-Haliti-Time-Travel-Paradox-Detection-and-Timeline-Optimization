
#include "../include/TimelineOptimizer.h"
#include "../include/ParadoxDetector.h"

#include <iostream>
#include <vector>

using namespace std;

int main() {

    Graph graph;

    graph.addEvent(Event(1, "Event 1", 1900, "London", 1.0));
    graph.addEvent(Event(2, "Event 2", 1920, "London", 1.0));

    // Two parallel edges from Event 1 to Event 2
    graph.addEdge(Edge(1, 2, RelationType::CAUSES, 2.0));
    graph.addEdge(Edge(1, 2, RelationType::DEPENDS_ON, 3.0));

    // One edge returning from Event 2 to Event 1
    graph.addEdge(Edge(2, 1, RelationType::TIME_TRAVEL, 10.0));

    cout << "=== PARALLEL EDGES TEST ===" << endl;

    ParadoxDetector detector;

    if (!detector.detectCycle(graph)) {
        cout << "ERROR: Cycle was not detected." << endl;
        return 1;
    }

    cout << "Cycle detected: ";

    for (int eventId : detector.getDetectedCycle()) {
        cout << eventId << " ";
    }

    cout << endl;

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
    if (!detector.detectCycle(graph)) {
        cout << "SUCCESS: No cycles remain." << endl;
    }
    else {
        cout << "ERROR: A cycle still exists!" << endl;
        return 1;
    }

    // Both parallel edges must be removed:
    // 1 -> 2, cost 2
    // 1 -> 2, cost 3
    // Total cost = 5
    //
    // Removing 2 -> 1 alone would cost 10.

    if (repairs.size() == 2 && totalCost == 5.0) {
        cout << "TEST PASSED: Parallel edges handled correctly." << endl;
    }
    else {
        cout << "TEST FAILED: Unexpected repair solution." << endl;
        return 1;
    }

    return 0;
}
