#ifndef EXHAUSTIVE_OPTIMIZER_H
#define EXHAUSTIVE_OPTIMIZER_H

#include "Graph.h"
#include "ParadoxDetector.h"
#include "Repair.h"

#include <vector>
#include <limits>
#include <string>
#include <cstddef>

// Statistics collected during one exhaustive optimization run.
struct ExhaustiveOptimizationStats {
    std::size_t searchNodes = 0;
    std::size_t validSolutionsFound = 0;
    std::size_t prunedBranches = 0;
};

class ExhaustiveOptimizer {
private:

    double minimumCost;

    std::vector<int> bestEdges;

    ExhaustiveOptimizationStats stats;

    void search(
        const Graph& graph,
        const std::vector<int>& activeEdges,
        int position,
        std::vector<int>& selectedEdges,
        double currentCost
    ) {

        ++stats.searchNodes;

        // Prune solutions that are already more expensive.
        if (currentCost > minimumCost) {

            ++stats.prunedBranches;

            return;
        }

        // Check whether every cycle has been removed.
        ParadoxDetector detector;

        if (!detector.detectCycle(graph)) {

            // Count every cycle-free repair set reached.
            ++stats.validSolutionsFound;

            minimumCost = currentCost;

            bestEdges = selectedEdges;

            return;
        }

        // No more edges available.
        if (position >= static_cast<int>(activeEdges.size())) {
            return;
        }

        int edgeIndex = activeEdges[position];

        // Option 1: Remove the current edge.
        Graph modifiedGraph = graph;

        modifiedGraph.deactivateEdge(edgeIndex);

        selectedEdges.push_back(edgeIndex);

        search(
            modifiedGraph,
            activeEdges,
            position + 1,
            selectedEdges,
            currentCost +
                graph.getEdges()[edgeIndex].modificationCost
        );

        selectedEdges.pop_back();

        // Option 2: Keep the current edge.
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

        // Reset statistics for every optimization run.
        stats = ExhaustiveOptimizationStats{};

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

    // Return statistics from the most recent optimization run.
    const ExhaustiveOptimizationStats& getStats() const {
        return stats;
    }
};

#endif