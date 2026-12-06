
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
#include <chrono>
#include <cmath>

struct OptimizationStats {
    std::size_t searchNodes = 0;
    std::size_t lowerBoundCalculations = 0;
    std::size_t prunedBranches = 0;
    std::size_t maximumDepth = 0;
    std::size_t validSolutionsFound = 0;

    double lowerBoundTimeMs = 0.0;
};

class TimelineOptimizer {
private:

    static constexpr double COST_EPSILON = 1e-9;

    double minimumCost = std::numeric_limits<double>::max();

    std::vector<int> bestEdges;

    std::vector<std::vector<int>> optimalSolutions;

    std::size_t solutionLimit = 10;

    OptimizationStats stats;

    // Stores states already explored by the search.
    // Each state is identified by its removed edge indices.
    std::unordered_set<std::string> visitedStates;

    // Generate a unique key for a set of removed edges.
    std::string makeStateKey(
        const std::vector<int>& selectedEdges
    ) const {

        std::vector<int> normalized = selectedEdges;

        std::sort(normalized.begin(), normalized.end());

        std::string key;

        for (int edgeIndex : normalized) {
            key += std::to_string(edgeIndex);
            key += ',';
        }

        return key;
    }

    // Collect all active edge indices belonging to a detected cycle.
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

    // Store a solution if it is optimal and not already present.
    void recordSolution(
        double currentCost,
        const std::vector<int>& selectedEdges
    ) {

        if (currentCost < minimumCost - COST_EPSILON) {

            minimumCost = currentCost;

            optimalSolutions.clear();

            bestEdges.clear();
        }

        if (std::fabs(currentCost - minimumCost) > COST_EPSILON) {
            return;
        }

        std::vector<int> normalizedSolution = selectedEdges;

        std::sort(
            normalizedSolution.begin(),
            normalizedSolution.end()
        );

        if (std::find(
                optimalSolutions.begin(),
                optimalSolutions.end(),
                normalizedSolution
            ) != optimalSolutions.end()) {

            return;
        }

        if (optimalSolutions.size() < solutionLimit) {

            optimalSolutions.push_back(normalizedSolution);
        }

        if (bestEdges.empty()) {
            bestEdges = normalizedSolution;
        }
    }

    // Find an initial valid repair using a greedy strategy.
    // This provides an upper bound, not the final answer.
    bool findGreedyInitialSolution(Graph graph) {

        std::vector<int> selectedEdges;

        double totalCost = 0.0;

        ParadoxDetector detector;

        while (detector.detectCycle(graph)) {

            const std::vector<int>& cycle =
                detector.getDetectedCycle();

            std::vector<int> cycleEdges =
                collectCycleEdges(graph, cycle);

            if (cycleEdges.empty()) {
                return false;
            }

            const auto& edges = graph.getEdges();

            // Choose the cheapest edge in the detected cycle.
            int cheapestEdge = cycleEdges.front();

            for (int edgeIndex : cycleEdges) {

                if (edges[edgeIndex].modificationCost <
                    edges[cheapestEdge].modificationCost) {

                    cheapestEdge = edgeIndex;
                }
            }

            totalCost += edges[cheapestEdge].modificationCost;

            selectedEdges.push_back(cheapestEdge);

            graph.deactivateEdge(cheapestEdge);
        }

        // Only store the initial solution if it is cycle-free.
        if (detector.detectCycle(graph)) {
            return false;
        }

        recordSolution(totalCost, selectedEdges);

        return true;
    }

    // Calculate a lower bound using edge-disjoint cycles.
    double calculateLowerBound(const Graph& graph) {

        Graph temporaryGraph = graph;

        double lowerBound = 0.0;

        ParadoxDetector detector;

        while (detector.detectCycle(temporaryGraph)) {

            const std::vector<int>& cycle =
                detector.getDetectedCycle();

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

            // Remove all edges belonging to this cycle.
            for (int edgeIndex : cycleEdges) {
                temporaryGraph.deactivateEdge(edgeIndex);
            }
        }

        return lowerBound;
    }

    // Branch and Bound search with backtracking and memoization.
    void search(
        Graph& graph,
        std::vector<int>& selectedEdges,
        double currentCost,
        std::size_t depth
    ) {

        // Avoid exploring the same removed-edge set twice.
        std::string stateKey = makeStateKey(selectedEdges);

        if (!visitedStates.insert(stateKey).second) {
            return;
        }

        ++stats.searchNodes;

        stats.maximumDepth = std::max(
            stats.maximumDepth,
            depth
        );

        ParadoxDetector detector;

        // A solution is valid when no directed cycle remains.
        if (!detector.detectCycle(graph)) {

            ++stats.validSolutionsFound;

            recordSolution(currentCost, selectedEdges);

            return;
        }

        // Calculate the lower bound.
        ++stats.lowerBoundCalculations;

        const auto lowerBoundStart =
            std::chrono::steady_clock::now();

        double lowerBound = calculateLowerBound(graph);

        const auto lowerBoundEnd =
            std::chrono::steady_clock::now();

        stats.lowerBoundTimeMs +=
            std::chrono::duration<double, std::milli>(
                lowerBoundEnd - lowerBoundStart
            ).count();

        // Prune only when the branch cannot reach the best cost.
        // Equality is allowed to preserve alternative optimal solutions.
        if (currentCost + lowerBound >
            minimumCost + COST_EPSILON) {

            ++stats.prunedBranches;

            return;
        }

        const std::vector<int>& cycle =
            detector.getDetectedCycle();

        const auto& edges = graph.getEdges();

        std::vector<int> cycleEdges =
            collectCycleEdges(graph, cycle);

        if (cycleEdges.empty()) {
            return;
        }

        // Explore cheaper edges first.
        std::sort(
            cycleEdges.begin(),
            cycleEdges.end(),
            [&edges](int a, int b) {

                return edges[a].modificationCost <
                       edges[b].modificationCost;
            }
        );

        // Explore each possible edge removal.
        for (int edgeIndex : cycleEdges) {

            double edgeCost =
                edges[edgeIndex].modificationCost;

            graph.deactivateEdge(edgeIndex);

            selectedEdges.push_back(edgeIndex);

            search(
                graph,
                selectedEdges,
                currentCost + edgeCost,
                depth + 1
            );

            selectedEdges.pop_back();

            graph.activateEdge(edgeIndex);
        }
    }

public:

    // Find up to maxSolutions distinct minimum-cost repair sets.
    std::vector<std::vector<Repair>> findAlternativeRepairs(
        const Graph& graph,
        std::size_t maxSolutions = 10
    ) {

        stats = OptimizationStats{};

        if (maxSolutions == 0) {
            maxSolutions = 1;
        }

        solutionLimit = maxSolutions;

        std::vector<std::vector<int>> combinedSolutions(1);

        const auto& originalEdges = graph.getEdges();
        const auto& originalEvents = graph.getEvents();

        bool foundCyclicComponent = false;

        // Step 1: Identify strongly connected components.
        SCCDetector sccDetector;

        const auto& components =
            sccDetector.findSCCs(graph);

        // Step 2: Process each component independently.
        for (const auto& component : components) {

            std::unordered_set<int> componentVertices(
                component.begin(),
                component.end()
            );

            bool isCyclic = component.size() > 1;

            // A single vertex is cyclic only if it has a self-loop.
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

            if (!isCyclic) {
                continue;
            }

            foundCyclicComponent = true;

            // Step 3: Build a smaller graph for this SCC.
            Graph componentGraph;

            for (int eventId : component) {

                auto it = originalEvents.find(eventId);

                if (it != originalEvents.end()) {
                    componentGraph.addEvent(it->second);
                }
            }

            // Maps local edge indices to original graph indices.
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

            // Step 4: Reset optimization state for this SCC.
            minimumCost = std::numeric_limits<double>::max();

            bestEdges.clear();

            optimalSolutions.clear();

            visitedStates.clear();

            // Step 5: Find a greedy initial solution.
            // Its cost becomes the initial upper bound.
            findGreedyInitialSolution(componentGraph);

            // Step 6: Run exact Branch and Bound search.
            std::vector<int> selectedEdges;

            search(
                componentGraph,
                selectedEdges,
                0.0,
                0
            );

            if (optimalSolutions.empty()) {
                return {};
            }

            // Step 7: Map local solutions to original edge indices.
            std::vector<std::vector<int>> componentSolutions;

            for (const auto& localSolution : optimalSolutions) {

                std::vector<int> originalSolution;

                for (int localIndex : localSolution) {

                    originalSolution.push_back(
                        localToOriginal[localIndex]
                    );
                }

                std::sort(
                    originalSolution.begin(),
                    originalSolution.end()
                );

                componentSolutions.push_back(originalSolution);
            }

            // Step 8: Combine solutions from independent SCCs.
            std::vector<std::vector<int>> nextCombinedSolutions;

            for (const auto& existingSolution : combinedSolutions) {

                for (const auto& componentSolution : componentSolutions) {

                    std::vector<int> combined = existingSolution;

                    combined.insert(
                        combined.end(),
                        componentSolution.begin(),
                        componentSolution.end()
                    );

                    std::sort(combined.begin(), combined.end());

                    nextCombinedSolutions.push_back(combined);

                    if (nextCombinedSolutions.size() >= maxSolutions) {
                        break;
                    }
                }

                if (nextCombinedSolutions.size() >= maxSolutions) {
                    break;
                }
            }

            combinedSolutions = std::move(nextCombinedSolutions);
        }

        if (!foundCyclicComponent) {
            return {};
        }

        // Step 9: Convert edge-index solutions into Repair objects.
        std::vector<std::vector<Repair>> alternatives;

        for (const auto& solution : combinedSolutions) {

            std::vector<Repair> repairs;

            for (int originalIndex : solution) {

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

            alternatives.push_back(std::move(repairs));
        }

        return alternatives;
    }

    // Existing interface: return one minimum-cost repair solution.
    std::vector<Repair> findBestRepairs(const Graph& graph) {

        auto alternatives = findAlternativeRepairs(graph, 1);

        if (alternatives.empty()) {
            return {};
        }

        return alternatives.front();
    }

    // Return statistics from the most recent optimization run.
    const OptimizationStats& getStats() const {
        return stats;
    }
};

#endif
