
#include "../include/TimelineValidator.h"

#include <iostream>
#include <string>

using namespace std;

void printResult(const string& testName, bool passed) {
    cout << testName << ": "
         << (passed ? "PASS" : "FAIL") << '\n';
}

int main() {

    cout << "========================================\n";
    cout << " TIMELINE CHRONOLOGICAL VALIDATION TEST\n";
    cout << "========================================\n\n";

    Graph graph;

    graph.addEvent(
        Event(1, "Historical event", 1900, "Location A", 1.0)
    );

    graph.addEvent(
        Event(2, "Future event", 2020, "Location B", 1.0)
    );

    TimelineValidator validator;

    // TEST 1: Valid forward chronological CAUSES.
    graph.addEdge(
        Edge(1, 2, RelationType::CAUSES, 2.0)
    );

    auto issues = validator.validate(graph);

    bool test1 = issues.empty();

    cout << "TEST 1: Forward CAUSES relationship\n";
    cout << "Expected: Valid\n";
    cout << "Actual: "
         << (test1 ? "Valid" : "Invalid") << '\n';

    printResult("Result", test1);
    cout << '\n';

    // TEST 2: Invalid backward chronological CAUSES.
    graph.addEdge(
        Edge(2, 1, RelationType::CAUSES, 2.0)
    );

    issues = validator.validate(graph);

    bool test2 =
        issues.size() == 1 &&
        issues[0].sourceEventId == 2 &&
        issues[0].destinationEventId == 1;

    cout << "TEST 2: Backward CAUSES relationship\n";
    cout << "Expected: One validation issue\n";
    cout << "Actual: " << issues.size()
         << " validation issue(s)\n";

    printResult("Result", test2);
    cout << '\n';

    // TEST 3: Backward TIME_TRAVEL is allowed.
    Graph timeTravelGraph;

    timeTravelGraph.addEvent(
        Event(1, "Past event", 1900, "Location A", 1.0)
    );

    timeTravelGraph.addEvent(
        Event(2, "Future event", 2020, "Location B", 1.0)
    );

    timeTravelGraph.addEdge(
        Edge(2, 1, RelationType::TIME_TRAVEL, 2.0)
    );

    issues = validator.validate(timeTravelGraph);

    bool test3 = issues.empty();

    cout << "TEST 3: Backward TIME_TRAVEL relationship\n";
    cout << "Expected: Valid\n";
    cout << "Actual: "
         << (test3 ? "Valid" : "Invalid") << '\n';

    printResult("Result", test3);
    cout << '\n';

    // TEST 4: Inactive backward CAUSES is ignored.
    Graph inactiveGraph;

    inactiveGraph.addEvent(
        Event(1, "Past event", 1900, "Location A", 1.0)
    );

    inactiveGraph.addEvent(
        Event(2, "Future event", 2020, "Location B", 1.0)
    );

    inactiveGraph.addEdge(
        Edge(2, 1, RelationType::CAUSES, 2.0)
    );

    inactiveGraph.deactivateEdge(0);

    issues = validator.validate(inactiveGraph);

    bool test4 = issues.empty();

    cout << "TEST 4: Inactive backward CAUSES relationship\n";
    cout << "Expected: Valid (inactive edge ignored)\n";
    cout << "Actual: "
         << (test4 ? "Valid" : "Invalid") << '\n';

    printResult("Result", test4);
    cout << '\n';

    // TEST 5: Equal timestamps are invalid for CAUSES.
    Graph equalTimestampGraph;

    equalTimestampGraph.addEvent(
        Event(1, "Event A", 2000, "Location A", 1.0)
    );

    equalTimestampGraph.addEvent(
        Event(2, "Event B", 2000, "Location B", 1.0)
    );

    equalTimestampGraph.addEdge(
        Edge(1, 2, RelationType::CAUSES, 2.0)
    );

    issues = validator.validate(equalTimestampGraph);

    bool test5 = issues.size() == 1;

    cout << "TEST 5: Equal timestamps in CAUSES relationship\n";
    cout << "Expected: One validation issue\n";
    cout << "Actual: " << issues.size()
         << " validation issue(s)\n";

    printResult("Result", test5);
    cout << '\n';

    cout << "========================================\n";

    if (test1 && test2 && test3 && test4 && test5) {
        cout << "ALL CHRONOLOGICAL VALIDATION TESTS PASSED\n";
    } else {
        cout << "SOME CHRONOLOGICAL VALIDATION TESTS FAILED\n";
    }

    cout << "========================================\n";

    return 0;
}
