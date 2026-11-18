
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

class TimelineOptimizer {
private:

    double minimumCost;
    std::vector<int> bestEdges;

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

            for (int i = 0;
                 i < static_cast<int>(cycle.size()) - 1;
                 i++) {

                int source = cycle[i];
                int destination = cycle[i + 1];

                for (int j = 0;
                     j < static_cast<int>(edges.size());
                     j++) {

                    if (edges[j].active &&
                        edges[j].source == source &&
                        edges[j].destination == destination) {

                        cycleEdges.push_back(j);

                        cheapestCost = std::min(
                            cheapestCost,
                            edges[j].modificationCost
                        );
                    }
                }
            }

            if (cycleEdges.empty()) {
                break;
            }

            lowerBound += cheapestCost;

            for (int edgeIndex : cycleEdges) {
                temporaryGraph.deactivateEdge(edgeIndex);
            }
        }

        return lowerBound;
    }

    // Branch and Bound search within one graph
    void search(
        const Graph& graph,
        std::vector<int>& selectedEdges,
        double currentCost
    ) {

        ParadoxDetector detector;

        if (!detector.detectCycle(graph)) {

            if (currentCost < minimumCost) {
                minimumCost = currentCost;
                bestEdges = selectedEdges;
            }

            return;
        }

        double lowerBound = calculateLowerBound(graph);

        if (currentCost + lowerBound >= minimumCost) {
            return;
        }

        const std::vector<int>& cycle =
            detector.getDetectedCycle();

        const auto& edges = graph.getEdges();

        std::vector<int> cycleEdges;

        for (int i = 0;
             i < static_cast<int>(cycle.size()) - 1;
             i++) {

            int source = cycle[i];
            int destination = cycle[i + 1];

            for (int j = 0;
                 j < static_cast<int>(edges.size());
                 j++) {

                if (edges[j].active &&
                    edges[j].source == source &&
                    edges[j].destination == destination) {

                    cycleEdges.push_back(j);
                }
            }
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

        for (int edgeIndex : cycleEdges) {

            Graph modifiedGraph = graph;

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

        std::vector<Repair> repairs;

        const auto& originalEdges = graph.getEdges();
        const auto& originalEvents = graph.getEvents();

        // Step 1: Identify strongly connected components
        SCCDetector sccDetector;

        const auto& components =
            sccDetector.findSCCs(graph);

        // Step 2: Process each component independently
        for (const auto& component : components) {

            // Identify the vertices belonging to this component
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
                0.0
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
};

#endif
