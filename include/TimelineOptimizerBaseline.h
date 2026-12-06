
#ifndef TIMELINE_OPTIMIZER_BASELINE_H
#define TIMELINE_OPTIMIZER_BASELINE_H

#include "Graph.h"
#include "ParadoxDetector.h"
#include "Repair.h"

#include <vector>
#include <limits>
#include <string>

class TimelineOptimizerBaseline {
private:

    // Calculate a lower bound using edge-disjoint cycles
    double calculateLowerBound(const Graph& graph) {

        Graph temporaryGraph = graph;

        double lowerBound = 0.0;

        ParadoxDetector detector;

        while (detector.detectCycle(temporaryGraph)) {

            const std::vector<int>& cycle =
                detector.getDetectedCycle();

            const auto& edges = temporaryGraph.getEdges();

            double cheapestCost =
                std::numeric_limits<double>::max();

            std::vector<int> cycleEdges;

            // Find all edges belonging to the detected cycle
            for (int i = 0; i < static_cast<int>(cycle.size()) - 1; i++) {

                int source = cycle[i];
                int destination = cycle[i + 1];

                for (int j = 0; j < static_cast<int>(edges.size()); j++) {

                    if (edges[j].active &&
                        edges[j].source == source &&
                        edges[j].destination == destination) {

                        cycleEdges.push_back(j);

                        if (edges[j].modificationCost < cheapestCost) {
                            cheapestCost = edges[j].modificationCost;
                        }
                    }
                }
            }

            if (cycleEdges.empty()) {
                break;
            }

            // Add the cheapest edge cost to the lower bound
            lowerBound += cheapestCost;

            // Remove the cycle's edges from the temporary graph
            for (int edgeIndex : cycleEdges) {
                temporaryGraph.deactivateEdge(edgeIndex);
            }
        }

        return lowerBound;
    }
    double minimumCost;
    std::vector<int> bestEdges;

    
void search(
    const Graph& graph,
    std::vector<int>& selectedEdges,
    double currentCost
) {

    // Check whether the current graph contains a cycle
    ParadoxDetector detector;

    if (!detector.detectCycle(graph)) {
        if (currentCost < minimumCost) {
            minimumCost = currentCost;
            bestEdges = selectedEdges;
        }
        return;
    }

    // Calculate the lower bound of the remaining repair cost
    double lowerBound = calculateLowerBound(graph);

    // Prune branches that cannot produce a better solution
    if (currentCost + lowerBound >= minimumCost) {
        return;
    }

    // Get the detected cycle
    const std::vector<int>& cycle =
        detector.getDetectedCycle();

    const auto& edges = graph.getEdges();

    // Collect the active edges belonging to this cycle
    std::vector<int> cycleEdges;

    for (int i = 0; i < static_cast<int>(cycle.size()) - 1; i++) {

        int source = cycle[i];
        int destination = cycle[i + 1];

        for (int j = 0; j < static_cast<int>(edges.size()); j++) {

            if (edges[j].active &&
                edges[j].source == source &&
                edges[j].destination == destination) {

                cycleEdges.push_back(j);
            }
        }
    }

    // Branch only on edges belonging to the detected cycle
    for (int edgeIndex : cycleEdges) {

        Graph modifiedGraph = graph;

        // Remove the selected edge
        modifiedGraph.deactivateEdge(edgeIndex);

        selectedEdges.push_back(edgeIndex);

        search(
            modifiedGraph,
            selectedEdges,
            currentCost + edges[edgeIndex].modificationCost
        );

        selectedEdges.pop_back();
    }
}


public:
    std::vector<Repair> findBestRepairs(const Graph& graph) {

        minimumCost = std::numeric_limits<double>::max();
        bestEdges.clear();

        std::vector<int> activeEdges;

       const auto& edges = graph.getEdges();

std::vector<int> selectedEdges;

search(
    graph,
    selectedEdges,
    0.0
);

        std::vector<Repair> repairs;

        if (minimumCost == std::numeric_limits<double>::max()) {
            return repairs;
        }

        for (int edgeIndex : bestEdges) {
            const Edge& edge = edges[edgeIndex];

            repairs.emplace_back(
                RepairType::REMOVE_EDGE,
                edgeIndex,
                edge.modificationCost,
                "Remove relationship " +
                std::to_string(edge.source) +
                " -> " +
                std::to_string(edge.destination)
            );
        }

        return repairs;
    }
};

#endif
