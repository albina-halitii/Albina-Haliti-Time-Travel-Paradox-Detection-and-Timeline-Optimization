
#include "../include/TimelineOptimizer.h"
#include "../include/ExhaustiveOptimizer.h"

#include <iostream>
#include <string>
#include <vector>
#include <cmath>

using namespace std;

Graph createBenchmarkGraph(int size) {

    Graph graph;

    for (int i = 1; i <= size; i++) {
        graph.addEvent(
            Event(i, "Event " + to_string(i),
                  i * 10, "Location", 1.0)
        );
    }

    for (int i = 1; i < size; i++) {
        graph.addEdge(
            Edge(i, i + 1, RelationType::CAUSES, 5.0)
        );
    }

    graph.addEdge(
        Edge(size, 1, RelationType::TIME_TRAVEL, 2.0)
    );

    if (size >= 8) {
        graph.addEdge(
            Edge(1, 3, RelationType::CAUSES, 4.0)
        );

        graph.addEdge(
            Edge(3, 5, RelationType::CAUSES, 3.0)
        );
    }

    if (size >= 10) {
        graph.addEdge(
            Edge(2, 5, RelationType::CAUSES, 6.0)
        );

        graph.addEdge(
            Edge(5, 1, RelationType::TIME_TRAVEL, 1.0)
        );
    }

    return graph;
}

double calculateRepairCost(const vector<Repair>& repairs) {

    double totalCost = 0.0;

    for (const Repair& repair : repairs) {
        totalCost += repair.cost;
    }

    return totalCost;
}

int main(int argc, char* argv[]) {

    if (argc < 2) {
        cout << "Usage: ./memory_benchmark exhaustive|bb\n";
        return 1;
    }

    string algorithm = argv[1];

    // Use the same graph for both algorithms.
    const int graphSize = 12;

    Graph graph = createBenchmarkGraph(graphSize);

    vector<Repair> repairs;

    cout << "===== MEMORY BENCHMARK =====\n";
    cout << "Algorithm: " << algorithm << '\n';
    cout << "Events: " << graphSize << '\n';
    cout << "Edges: " << graph.getEdges().size() << '\n';

    if (algorithm == "exhaustive") {

        ExhaustiveOptimizer optimizer;
        repairs = optimizer.findBestRepairs(graph);

    } else if (algorithm == "bb") {

        TimelineOptimizer optimizer;
        repairs = optimizer.findBestRepairs(graph);

    } else {

        cout << "Unknown algorithm.\n";
        return 1;
    }

    ParadoxDetector detector;

    Graph repairedGraph = graph;

    for (const Repair& repair : repairs) {
        repairedGraph.deactivateEdge(repair.targetId);
    }

    cout << "Repair cost: "
         << calculateRepairCost(repairs) << '\n';

    cout << "Cycle-free: "
         << (!detector.detectCycle(repairedGraph) ? "YES" : "NO")
         << '\n';

    cout << "===== BENCHMARK COMPLETE =====\n";

    return 0;
}
