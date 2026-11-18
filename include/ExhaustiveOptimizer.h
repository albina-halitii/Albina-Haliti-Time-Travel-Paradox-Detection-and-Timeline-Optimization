
#ifndef EXHAUSTIVE_OPTIMIZER_H
#define EXHAUSTIVE_OPTIMIZER_H

#include "Graph.h"
#include "ParadoxDetector.h"
#include "Repair.h"

#include <vector>
#include <limits>
#include <string>

class ExhaustiveOptimizer {
private:
    double minimumCost;
    std::vector<int> bestEdges;

    void search(
        const Graph& graph,
        const std::vector<int>& activeEdges,
        int position,
        std::vector<int>& selectedEdges,
        double currentCost
    ) {
        // Prune solutions that are already more expensive
        if (currentCost >= minimumCost) {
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

        int edgeIndex = activeEdges[position];

        // Option 1: Remove the current edge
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
