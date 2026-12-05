
#include "../include/Graph.h"
#include "../include/ParadoxDetector.h"

#include <iostream>

using namespace std;

int main() {

    cout << "========================================\n";
    cout << " GRANDFATHER PARADOX TEST\n";
    cout << "========================================\n\n";

    Graph graph;

    // Event A: A person is born in 1900.
    graph.addEvent(
        Event(1, "Person is born", 1900, "Location A", 1.0)
    );

    // Event B: The person travels back from 2020.
    graph.addEvent(
        Event(2, "Person travels through time", 2020, "Location B", 2.0)
    );

    // Event C: The person prevents their own birth in 1980.
    graph.addEvent(
        Event(3, "Person prevents their own birth", 1980, "Location C", 3.0)
    );

    // A -> B: Birth leads to the person's existence and time travel.
    graph.addEdge(
        Edge(1, 2, RelationType::CAUSES, 5.0)
    );

    // B -> C: The person travels to the past.
    graph.addEdge(
        Edge(2, 3, RelationType::TIME_TRAVEL, 2.0)
    );

    // C -> A: Preventing the birth contradicts the original birth.
    graph.addEdge(
        Edge(3, 1, RelationType::PREVENTS, 3.0)
    );

    cout << "Events created: " << graph.getEvents().size() << '\n';
    cout << "Relationships created: " << graph.getEdges().size() << "\n\n";

    ParadoxDetector detector;

    // Test 1: Detect the causal cycle.
    bool paradoxDetected = detector.detectCycle(graph);

    cout << "TEST 1: PARADOX DETECTION\n";
    cout << "----------------------------------------\n";

    cout << "Expected: Cycle detected\n";
    cout << "Actual:   "
         << (paradoxDetected ? "Cycle detected" : "No cycle detected")
         << '\n';

    cout << "Result:   "
         << (paradoxDetected ? "PASS" : "FAIL")
         << "\n\n";

    // Test 2: Remove the relationship that closes the cycle.
    Graph repairedGraph = graph;

    // Edge index 2 represents C -> A (PREVENTS).
    repairedGraph.deactivateEdge(2);

    bool cycleRemains = detector.detectCycle(repairedGraph);

    cout << "TEST 2: PARADOX REPAIR\n";
    cout << "----------------------------------------\n";

    cout << "Expected: No cycle after removing C -> A\n";
    cout << "Actual:   "
         << (cycleRemains ? "Cycle still exists" : "No cycle detected")
         << '\n';

    cout << "Result:   "
         << (!cycleRemains ? "PASS" : "FAIL")
         << "\n\n";

    // Final verification.
    cout << "========================================\n";

    if (paradoxDetected && !cycleRemains) {
        cout << "GRANDFATHER PARADOX TEST: ALL TESTS PASSED\n";
    } else {
        cout << "GRANDFATHER PARADOX TEST: FAILED\n";
    }

    cout << "========================================\n";

    return 0;
}
