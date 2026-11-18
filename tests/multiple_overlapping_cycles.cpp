
#include "../include/TimelineOptimizer.h"
#include "../include/ParadoxDetector.h"

#include <iostream>
#include <vector>

using namespace std;

int main() {

    Graph graph;

    // Create events
    for (int i = 1; i <= 5; i++) {
        graph.addEvent(
            Event(i, "Event " + to_string(i), 1900 + i, "London", 1.0)
        );
    }

    // Three overlapping cycles:
    //
    // Cycle 1: 1 -> 2 -> 3 -> 1
    // Cycle 2: 1 -> 2 -> 4 -> 1
    // Cycle 3: 1 -> 2 -> 5 -> 1
    //
    // Edge 1 -> 2 is shared by all three cycles.

    graph.addEdge(Edge(1, 2, RelationType::CAUSES, 8.0));

    graph.addEdge(Edge(2, 3, RelationType::CAUSES, 3.0));
    graph.addEdge(Edge(3, 1, RelationType::CAUSES, 4.0));

    graph.addEdge(Edge(2, 4, RelationType::CAUSES, 2.0));
    graph.addEdge(Edge(4, 1, RelationType::CAUSES, 3.0));

    graph.addEdge(Edge(2, 5, RelationType::CAUSES, 5.0));
    graph.addEdge(Edge(5, 1, RelationType::CAUSES, 2.0));

    cout << "=== MULTIPLE OVERLAPPING CYCLES ===" << endl;

    TimelineOptimizer optimizer;

    vector<Repair> repairs = optimizer.findBestRepairs(graph);

    double totalCost = 0.0;

    cout << "\nRecommended repairs:" << endl;

    for (const Repair& repair : repairs) {
        cout << repair.description
             << " | Cost: " << repair.cost << endl;

        totalCost += repair.cost;
    }

    cout << "\nTotal repair cost: " << totalCost << endl;

    // Apply the recommended repairs
    for (const Repair& repair : repairs) {
        graph.deactivateEdge(repair.targetId);
    }

    // Verify that no cycles remain
    ParadoxDetector detector;

    cout << "\n=== VERIFICATION ===" << endl;

    if (!detector.detectCycle(graph)) {
        cout << "SUCCESS: No cycles remain." << endl;
    }
    else {
        cout << "ERROR: A cycle still exists!" << endl;
        return 1;
    }

    // Expected optimal solution:
    // Remove edge 1 -> 2, with cost 8.
    // This single removal breaks all three cycles.

    if (totalCost == 7.0 && repairs.size() == 3) {
        cout << "TEST PASSED: Optimal repair found." << endl;
    }
    else {
        cout << "TEST FAILED: Unexpected repair solution." << endl;
        return 1;
    }

    return 0;
}
