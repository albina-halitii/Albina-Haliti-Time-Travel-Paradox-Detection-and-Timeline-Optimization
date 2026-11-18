
#ifndef PARADOX_DETECTOR_H
#define PARADOX_DETECTOR_H

#include "Graph.h"

#include <vector>
#include <unordered_map>
#include <algorithm>

class ParadoxDetector {
private:
    std::unordered_map<int, int> state;
    std::vector<int> currentPath;
    std::vector<int> detectedCycle;

    bool dfs(
        int node,
        const std::unordered_map<int, std::vector<int>>& adjacencyList
    ) {
        state[node] = 1;
        currentPath.push_back(node);

        auto it = adjacencyList.find(node);

        if (it != adjacencyList.end()) {
            for (int neighbor : it->second) {

                if (state[neighbor] == 0) {
                    if (dfs(neighbor, adjacencyList)) {
                        return true;
                    }
                }
                else if (state[neighbor] == 1) {
                    auto cycleStart = std::find(
                        currentPath.begin(),
                        currentPath.end(),
                        neighbor
                    );

                    detectedCycle.assign(
                        cycleStart,
                        currentPath.end()
                    );

                    detectedCycle.push_back(neighbor);
                    return true;
                }
            }
        }

        currentPath.pop_back();
        state[node] = 2;

        return false;
    }

public:
    bool detectCycle(const Graph& graph) {
        state.clear();
        currentPath.clear();
        detectedCycle.clear();

        const auto& adjacencyList = graph.getAdjacencyList();
        const auto& events = graph.getEvents();

        for (const auto& pair : events) {
            int eventId = pair.first;

            if (state[eventId] == 0) {
                if (dfs(eventId, adjacencyList)) {
                    return true;
                }
            }
        }

        return false;
    }

    const std::vector<int>& getDetectedCycle() const {
        return detectedCycle;
    }
};

#endif
