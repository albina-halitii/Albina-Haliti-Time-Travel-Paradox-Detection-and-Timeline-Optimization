
#ifndef TIMELINE_OPTIMIZER_H
#define TIMELINE_OPTIMIZER_H

#include "Graph.h"
#include "ParadoxDetector.h"
#include "SCCDetector.h"
#include "Repair.h"

#include <vector>
#include <limits>
#include <string>
#include <unordered_set>
#include <algorithm>
#include <cstddef>

// Statistics collected during one optimization run
struct OptimizationStats {
    std::size_t searchNodes = 0;
    std::size_t lowerBoundCalculations = 0;
    std::size_t prunedBranches = 0;
    std::size_t maximumDepth = 0;
};

class TimelineOptimizer {
private:

    double minimumCost;
    std::vector<int> bestEdges;

    OptimizationStats stats;

    // Collect all active edge indices belonging to a detected cycle.
    // Uses outgoing edge indices instead of scanning the entire edge list.
    std::vector<int> collectCycleEdges(
        const Graph& graph,
        const std::vector<int>& cycle
    ) const {

        std::vector<int> cycleEdges;

        const auto& edges = graph.getEdges();

        for (int i = 0;
             i < static_cast<int>(cycle.size()) - 1;
             i++) {

            int source = cycle[i];
            int destination = cycle[i + 1];

            const auto& outgoing =
                graph.getOutgoingEdgeIndices(source);

            for (int edgeIndex : outgoing) {

                const Edge& edge = edges[edgeIndex];

                if (edge.active &&
                    edge.destination == destination) {

                    cycleEdges.push_back(edgeIndex);
                }
            }
        }

        return cycleEdges;
    }

    // Calculate a lower bound using edge-disjoint cycles
    double calculateLowerBound(const Graph& graph) {

        // Keep this calculation isolated from the search graph
        Graph temporaryGraph = graph;

        double lowerBound = 0.0;

        ParadoxDetector detector;

        while (detector.detectCycle(temporaryGraph)) {

            const std::vector<int>& cycle =
                detector.getDetectedCycle();

            // Retrieve cycle edges using the edge-index adjacency structure
            std::vector<int> cycleEdges =
                collectCycleEdges(temporaryGraph, cycle);

            if (cycleEdges.empty()) {
                break;
            }

            const auto& edges = temporaryGraph.getEdges();

            double cheapestCost =
                std::numeric_limits<double>::max();

            for (int edgeIndex : cycleEdges) {

                cheapestCost = std::min(
                    cheapestCost,
                    edges[edgeIndex].modificationCost
                );
            }

            lowerBound += cheapestCost;

            // Remove all edges belonging to this cycle
            // This ensures subsequent cycles are edge-disjoint
            for (int edgeIndex : cycleEdges) {
                temporaryGraph.deactivateEdge(edgeIndex);
            }
        }

        return lowerBound;
    }

    // Branch and Bound search using backtracking
    void search(
        Graph& graph,
        std::vector<int>& selectedEdges,
        double currentCost,
        std::size_t depth
    ) {

        // Record search activity
        ++stats.searchNodes;

        stats.maximumDepth = std::max(
            stats.maximumDepth,
            depth
        );

        ParadoxDetector detector;

        if (!detector.detectCycle(graph)) {

            if (currentCost < minimumCost) {
                minimumCost = currentCost;
                bestEdges = selectedEdges;
            }

            return;
        }

        // Record and calculate the lower bound
        ++stats.lowerBoundCalculations;

        double lowerBound = calculateLowerBound(graph);

        // Prune branches that cannot improve the current solution
        if (currentCost + lowerBound >= minimumCost) {
            ++stats.prunedBranches;
            return;
        }

        const std::vector<int>& cycle =
            detector.getDetectedCycle();

        const auto& edges = graph.getEdges();

        // Retrieve cycle edges without scanning the entire edge list
        std::vector<int> cycleEdges =
            collectCycleEdges(graph, cycle);

        if (cycleEdges.empty()) {
            return;
        }

        // Explore cheaper edges first
        std::sort(
            cycleEdges.begin(),
            cycleEdges.end(),
            [&edges](int a, int b) {
                return edges[a].modificationCost <
                       edges[b].modificationCost;
            }
        );

        // Explore each possible edge removal
        for (int edgeIndex : cycleEdges) {

            double edgeCost =
                edges[edgeIndex].modificationCost;

            // Temporarily remove the edge
            graph.deactivateEdge(edgeIndex);

            selectedEdges.push_back(edgeIndex);

            // Explore this branch without copying the graph
            search(
                graph,
                selectedEdges,
                currentCost + edgeCost,
                depth + 1
            );

            selectedEdges.pop_back();

            // Restore the graph before exploring the next branch
            graph.activateEdge(edgeIndex);
        }
    }

public:

    std::vector<Repair> findBestRepairs(const Graph& graph) {

        // Reset statistics for this complete optimization run
        stats = OptimizationStats{};

        std::vector<Repair> repairs;

        const auto& originalEdges = graph.getEdges();
        const auto& originalEvents = graph.getEvents();

        // Step 1: Identify strongly connected components
        SCCDetector sccDetector;

        const auto& components =
            sccDetector.findSCCs(graph);

        // Step 2: Process each component independently
        for (const auto& component : components) {

            std::unordered_set<int> componentVertices(
                component.begin(),
                component.end()
            );

            bool isCyclic = component.size() > 1;

            // A single vertex is cyclic only if it has a self-loop
            if (!isCyclic) {

                int vertex = component.front();

                for (const Edge& edge : originalEdges) {

                    if (edge.active &&
                        edge.source == vertex &&
                        edge.destination == vertex) {

                        isCyclic = true;
                        break;
                    }
                }
            }

            // Ignore components without cycles
            if (!isCyclic) {
                continue;
            }

            // Step 3: Build a smaller graph for this SCC
            Graph componentGraph;

            for (int eventId : component) {

                auto it = originalEvents.find(eventId);

                if (it != originalEvents.end()) {
                    componentGraph.addEvent(it->second);
                }
            }

            // Maps local edge indices to original graph indices
            std::vector<int> localToOriginal;

            for (int i = 0;
                 i < static_cast<int>(originalEdges.size());
                 i++) {

                const Edge& edge = originalEdges[i];

                if (edge.active &&
                    componentVertices.count(edge.source) &&
                    componentVertices.count(edge.destination)) {

                    componentGraph.addEdge(edge);

                    localToOriginal.push_back(i);
                }
            }

            // Step 4: Optimize this component independently
            minimumCost = std::numeric_limits<double>::max();
            bestEdges.clear();

            std::vector<int> selectedEdges;

            search(
                componentGraph,
                selectedEdges,
                0.0,
                0
            );

            // Step 5: Map local repairs back to original indices
            for (int localIndex : bestEdges) {

                int originalIndex =
                    localToOriginal[localIndex];

                const Edge& edge = originalEdges[originalIndex];

                repairs.emplace_back(
                    RepairType::REMOVE_EDGE,
                    originalIndex,
                    edge.modificationCost,
                    "Remove relationship " +
                    std::to_string(edge.source) +
                    " -> " +
                    std::to_string(edge.destination)
                );
            }
        }

        return repairs;
    }

    // Return statistics from the most recent optimization run
    const OptimizationStats& getStats() const {
        return stats;
    }
};

#endif
