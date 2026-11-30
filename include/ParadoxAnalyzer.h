#ifndef PARADOX_ANALYZER_H
#define PARADOX_ANALYZER_H

#include "Graph.h"

#include <vector>
#include <unordered_set>

struct AnalyzedEdge {
    int edgeIndex;
    int source;
    int destination;
    RelationType type;
    double modificationCost;
};

struct CycleAnalysis {
    std::vector<int> eventIds;
    std::vector<AnalyzedEdge> relationships;

    bool hasTimeTravel;
    bool hasPrevention;
};

class ParadoxAnalyzer {
public:

    std::vector<CycleAnalysis> analyze(
        const Graph& graph,
        const std::vector<std::vector<int>>& components
    ) const {

        std::vector<CycleAnalysis> findings;

        const auto& adjacencyList = graph.getAdjacencyList();
        const auto& edges = graph.getEdges();

        for (const auto& component : components) {

            bool isCyclic = component.size() > 1;

            // A single event is cyclic only if it has a self-loop
            if (component.size() == 1) {

                int node = component[0];

                auto it = adjacencyList.find(node);

                if (it != adjacencyList.end()) {
                    for (int neighbor : it->second) {
                        if (neighbor == node) {
                            isCyclic = true;
                            break;
                        }
                    }
                }
            }

            if (!isCyclic) {
                continue;
            }

            std::unordered_set<int> members(
                component.begin(),
                component.end()
            );

            CycleAnalysis result;

            result.eventIds = component;
            result.hasTimeTravel = false;
            result.hasPrevention = false;

            // Collect active relationships inside this component
            for (std::size_t i = 0; i < edges.size(); i++) {

                const Edge& edge = edges[i];

                if (!edge.active) {
                    continue;
                }

                bool sourceInside =
                    members.count(edge.source) > 0;

                bool destinationInside =
                    members.count(edge.destination) > 0;

                if (sourceInside && destinationInside) {

                    AnalyzedEdge analyzed;

                    analyzed.edgeIndex = static_cast<int>(i);
                    analyzed.source = edge.source;
                    analyzed.destination = edge.destination;
                    analyzed.type = edge.type;
                    analyzed.modificationCost =
                        edge.modificationCost;

                    result.relationships.push_back(analyzed);

                    if (edge.type == RelationType::TIME_TRAVEL) {
                        result.hasTimeTravel = true;
                    }

                    if (edge.type == RelationType::PREVENTS) {
                        result.hasPrevention = true;
                    }
                }
            }

            findings.push_back(result);
        }

        return findings;
    }
};

#endif
