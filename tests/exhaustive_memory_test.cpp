
#include "../include/ExhaustiveOptimizer.h"

#include <iostream>
#include <vector>

using namespace std;

int main() {
    Graph graph;

    const int SIZE = 12;

    for (int i = 1; i <= SIZE; i++) {
        graph.addEvent(
            Event(i, "Event " + to_string(i), i * 10, "Location", 1.0)
        );
    }

    for (int i = 1; i < SIZE; i++) {
        graph.addEdge(
            Edge(i, i + 1, RelationType::CAUSES, 5.0)
        );
    }

    graph.addEdge(
        Edge(SIZE, 1, RelationType::TIME_TRAVEL, 2.0)
    );

    graph.addEdge(
        Edge(1, 3, RelationType::CAUSES, 4.0)
    );

    graph.addEdge(
        Edge(3, 5, RelationType::CAUSES, 3.0)
    );

    graph.addEdge(
        Edge(2, 5, RelationType::CAUSES, 6.0)
    );

    graph.addEdge(
        Edge(5, 1, RelationType::TIME_TRAVEL, 1.0)
    );

    ExhaustiveOptimizer optimizer;

    vector<Repair> repairs = optimizer.findBestRepairs(graph);

    cout << "EXHAUSTIVE SEARCH MEMORY TEST\n";
    cout << "Events: " << SIZE << '\n';
    cout << "Edges: " << graph.getEdges().size() << '\n';
    cout << "Repairs found: " << repairs.size() << '\n';

    return 0;
}
