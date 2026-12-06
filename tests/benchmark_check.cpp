
#include "../include/ExhaustiveOptimizer.h"
#include "../include/TimelineOptimizer.h"

int main() {
    Graph graph;

    ExhaustiveOptimizer exhaustive;
    TimelineOptimizer branchAndBound;

    exhaustive.findBestRepairs(graph);
    branchAndBound.findBestRepairs(graph);

    return 0;
}
