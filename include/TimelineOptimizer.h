
#ifndef TIMELINE_OPTIMIZER_H
#define TIMELINE_OPTIMIZER_H

#include "Graph.h"
#include "ParadoxDetector.h"
#include "Repair.h"

#include <vector>
#include <limits>
#include <string>

class TimelineOptimizer {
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
        const std::vector<int>& activeEdges,
        int position,
        std::vector<int>& selectedEdges,
        double currentCost
    ) {

        // Calculate the lower bound of the remaining repair cost
double lowerBound = calculateLowerBound(graph);

// Prune branches that cannot produce a better solution
if (currentCost + lowerBound >= minimumCost) {
    return;
}

        // Check whether every cycle has been removed
        ParadoxDetector detector;

        if (!detector.detectCycle(graph)) {
            minimumCost = currentCost;
            bestEdges = selectedEdges;
            return;
        }

        // No more edges available
        if (position >= static_cast<int>(activeEdges.size())) {
            return;
        }

        // Option 1: Remove the current edge
        int edgeIndex = activeEdges[position];

        Graph modifiedGraph = graph;
        modifiedGraph.deactivateEdge(edgeIndex);

        selectedEdges.push_back(edgeIndex);

        search(
            modifiedGraph,
            activeEdges,
            position + 1,
            selectedEdges,
            currentCost + graph.getEdges()[edgeIndex].modificationCost
        );

        selectedEdges.pop_back();

        // Option 2: Keep the current edge
        search(
            graph,
            activeEdges,
            position + 1,
            selectedEdges,
            currentCost
        );
    }

public:
    std::vector<Repair> findBestRepairs(const Graph& graph) {

        minimumCost = std::numeric_limits<double>::max();
        bestEdges.clear();

        std::vector<int> activeEdges;

        const auto& edges = graph.getEdges();

        for (int i = 0; i < static_cast<int>(edges.size()); i++) {
            if (edges[i].active) {
                activeEdges.push_back(i);
            }
        }

        std::vector<int> selectedEdges;

        search(
            graph,
            activeEdges,
            0,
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
