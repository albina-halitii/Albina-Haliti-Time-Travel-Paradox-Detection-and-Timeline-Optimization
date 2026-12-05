
#include "../include/Graph.h"
#include "../include/ParadoxDetector.h"
#include "../include/TimelineValidator.h"

#include <iostream>

using namespace std;

int main() {

    cout << "============================================\n";
    cout << " INTEGRATED PARADOX AND TIMELINE VALIDATION\n";
    cout << "============================================\n\n";

    Graph graph;

    // Create three historical events.
    graph.addEvent(
        Event(1, "Person is born", 1900, "Location A", 1.0)
    );

    graph.addEvent(
        Event(2, "Person travels through time", 2020, "Location B", 2.0)
    );

    graph.addEvent(
        Event(3, "Person prevents their own birth", 1980, "Location C", 3.0)
    );

    // Relationship 1: Birth causes the person's existence.
    graph.addEdge(
        Edge(1, 2, RelationType::CAUSES, 5.0)
    );

    // Relationship 2: Person travels from 2020 to 1980.
    graph.addEdge(
        Edge(2, 3, RelationType::TIME_TRAVEL, 2.0)
    );

    // Relationship 3: Preventing the birth contradicts event 1.
    graph.addEdge(
        Edge(3, 1, RelationType::PREVENTS, 3.0)
    );

    cout << "GRAPH INFORMATION\n";
    cout << "--------------------------------------------\n";
    cout << "Events: " << graph.getEvents().size() << '\n';
    cout << "Relationships: " << graph.getEdges().size() << "\n\n";

    // ==========================================
    // SYSTEM 1: CHRONOLOGICAL VALIDATION
    // ==========================================

    TimelineValidator validator;

    vector<TimelineValidationIssue> issues =
        validator.validate(graph);

    cout << "SYSTEM 1: CHRONOLOGICAL VALIDATION\n";
    cout << "--------------------------------------------\n";

    cout << "Expected: No chronological validation errors\n";
    cout << "Actual: " << issues.size()
         << " validation issue(s)\n";

    bool chronologyValid = issues.empty();

    cout << "Result: "
         << (chronologyValid ? "PASS" : "FAIL")
         << "\n\n";

    // ==========================================
    // SYSTEM 2: PARADOX DETECTION
    // ==========================================

    ParadoxDetector detector;

    bool paradoxDetected = detector.detectCycle(graph);

    cout << "SYSTEM 2: PARADOX DETECTION\n";
    cout << "--------------------------------------------\n";

    cout << "Expected: Causal cycle detected\n";
    cout << "Actual: "
         << (paradoxDetected ? "Cycle detected" : "No cycle detected")
         << '\n';

    cout << "Result: "
         << (paradoxDetected ? "PASS" : "FAIL")
         << "\n\n";

    // ==========================================
    // INTEGRATED RESULT
    // ==========================================

    cout << "INTEGRATED VERIFICATION\n";
    cout << "--------------------------------------------\n";

    cout << "Chronology valid: "
         << (chronologyValid ? "YES" : "NO") << '\n';

    cout << "Paradox detected: "
         << (paradoxDetected ? "YES" : "NO") << '\n';

    bool integratedTestPassed =
        chronologyValid && paradoxDetected;

    cout << "\nFINAL RESULT: "
         << (integratedTestPassed ? "PASS" : "FAIL")
         << '\n';

    cout << "============================================\n";

    return 0;
}
