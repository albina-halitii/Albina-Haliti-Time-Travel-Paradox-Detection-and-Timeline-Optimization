
#include "../include/TimelineOptimizer.h"
#include "../include/ParadoxDetector.h"

#include <iostream>
#include <vector>

using namespace std;

int main() {

    Graph graph;

    // Create two events
    graph.addEvent(Event(1, "Person is born", 1900, "London", 1.0));
    graph.addEvent(Event(2, "Person travels through time", 2000, "London", 1.0));

    // Create a self-loop and another normal edge
    graph.addEdge(Edge(1, 1, RelationType::TIME_TRAVEL, 3.0));
    graph.addEdge(Edge(1, 2, RelationType::CAUSES, 5.0));

    cout << "=== SELF-LOOP TEST ===" << endl;

    ParadoxDetector detector;

    if (detector.detectCycle(graph)) {
        cout << "Cycle detected: ";

        for (int eventId : detector.getDetectedCycle()) {
            cout << eventId << " ";
        }

        cout << endl;
    }
    else {
        cout << "ERROR: Self-loop was not detected." << endl;
        return 1;
    }

    // Find the minimum-cost repair
    TimelineOptimizer optimizer;

    vector<Repair> repairs = optimizer.findBestRepairs(graph);

    double totalCost = 0.0;

    cout << "\nRecommended repairs:" << endl;

    for (const Repair& repair : repairs) {
        cout << repair.description
             << " | Cost: " << repair.cost << endl;

        totalCost += repair.cost;
    }

    // Apply repairs
    for (const Repair& repair : repairs) {
        graph.deactivateEdge(repair.targetId);
    }

    cout << "\nTotal repair cost: " << totalCost << endl;

    // Verify the result
    if (!detector.detectCycle(graph)) {
        cout << "SUCCESS: No cycles remain." << endl;
    }
    else {
        cout << "ERROR: A cycle still exists!" << endl;
        return 1;
    }

    if (repairs.size() == 1 && totalCost == 3.0) {
        cout << "TEST PASSED: Self-loop repaired correctly." << endl;
    }
    else {
        cout << "TEST FAILED: Unexpected repair solution." << endl;
        return 1;
    }

    return 0;
}
