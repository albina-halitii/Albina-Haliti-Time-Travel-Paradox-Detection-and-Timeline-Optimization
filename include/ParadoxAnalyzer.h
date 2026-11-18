
#ifndef PARADOX_ANALYZER_H
#define PARADOX_ANALYZER_H

#include "Graph.h"

#include <vector>
#include <unordered_set>

struct CycleAnalysis {
    std::vector<int> eventIds;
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

            // Check whether this component contains a cycle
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

            bool hasTimeTravel = false;
            bool hasPrevention = false;

            // Examine relationships inside the component
            for (const Edge& edge : edges) {

                if (!edge.active) {
                    continue;
                }

                bool sourceInside = members.count(edge.source) > 0;
                bool destinationInside = members.count(edge.destination) > 0;

                if (sourceInside && destinationInside) {

                    if (edge.type == RelationType::TIME_TRAVEL) {
                        hasTimeTravel = true;
                    }

                    if (edge.type == RelationType::PREVENTS) {
                        hasPrevention = true;
                    }
                }
            }

            CycleAnalysis result;

            result.eventIds = component;
            result.hasTimeTravel = hasTimeTravel;
            result.hasPrevention = hasPrevention;

            findings.push_back(result);
        }

        return findings;
    }
};

#endif
