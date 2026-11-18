
#include "../include/TimelineOptimizer.h"
#include "../include/ExhaustiveOptimizer.h"

#include <iostream>
#include <chrono>
#include <vector>

using namespace std;
using namespace std::chrono;

int main() {

    vector<int> graphSizes = {5, 8, 10, 12};

    const int repetitions = 100;

    cout << "===== PERFORMANCE BENCHMARK =====\n\n";

    cout << "Events | Edges | Exhaustive (ms) | Branch and Bound (ms)\n";
    cout << "----------------------------------------------------------\n";

    for (int size : graphSizes) {

        Graph graph;

        // Create events
        for (int i = 1; i <= size; i++) {
            graph.addEvent(
                Event(i, "Event " + to_string(i), i * 10, "Location", 1.0)
            );
        }

        // Create a cycle through all events
        for (int i = 1; i < size; i++) {
            graph.addEdge(
                Edge(i, i + 1, RelationType::CAUSES, 5.0)
            );
        }

        graph.addEdge(
            Edge(size, 1, RelationType::TIME_TRAVEL, 2.0)
        );

        // Add extra edges to increase graph density
        if (size >= 8) {
            graph.addEdge(Edge(1, 3, RelationType::CAUSES, 4.0));
            graph.addEdge(Edge(3, 5, RelationType::CAUSES, 3.0));
        }

        if (size >= 10) {
            graph.addEdge(Edge(2, 5, RelationType::CAUSES, 6.0));
            graph.addEdge(Edge(5, 1, RelationType::TIME_TRAVEL, 1.0));
        }

     
// Measure Exhaustive Search
ExhaustiveOptimizer exhaustive;

double exhaustiveTotalTime = 0.0;
double exhaustiveCost = 0.0;

for (int run = 0; run < repetitions; run++) {

    auto start = high_resolution_clock::now();

    vector<Repair> repairs =
        exhaustive.findBestRepairs(graph);

    auto end = high_resolution_clock::now();

    exhaustiveTotalTime +=
        duration<double, milli>(end - start).count();

    if (run == 0) {
        for (const Repair& repair : repairs) {
            exhaustiveCost += repair.cost;
        }
    }
}

// Calculate average Exhaustive Search time
double exhaustiveAverageTime =
    exhaustiveTotalTime / repetitions;


// Measure Branch and Bound
TimelineOptimizer branchAndBound;

double bbTotalTime = 0.0;
double bbCost = 0.0;

for (int run = 0; run < repetitions; run++) {

    auto start = high_resolution_clock::now();

    vector<Repair> repairs =
        branchAndBound.findBestRepairs(graph);

    auto end = high_resolution_clock::now();

    bbTotalTime +=
        duration<double, milli>(end - start).count();

    if (run == 0) {
        for (const Repair& repair : repairs) {
            bbCost += repair.cost;
        }
    }
}

// Calculate average Branch and Bound time
double bbAverageTime = bbTotalTime / repetitions;


// Display results
cout << size << "      | "
     << graph.getEdges().size() << "     | "
     << exhaustiveAverageTime << "          | "
     << bbAverageTime << '\n';

if (exhaustiveCost != bbCost) {
    cout << "WARNING: Different repair costs!\n";
}
else {
    cout << "Both algorithms found repair cost: "
         << exhaustiveCost << "\n";
}

cout << "----------------------------------------------------------\n";
    }

    return 0;
}
