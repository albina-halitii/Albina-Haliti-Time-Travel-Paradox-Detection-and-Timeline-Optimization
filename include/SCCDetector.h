
#ifndef SCC_DETECTOR_H
#define SCC_DETECTOR_H

#include "Graph.h"

#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>

class SCCDetector {
private:
    std::unordered_map<int, int> index;
    std::unordered_map<int, int> lowLink;

    std::unordered_set<int> onStack;
    std::vector<int> stack;

    std::vector<std::vector<int>> components;

    int nextIndex = 0;

    void strongConnect(
        int node,
        const std::unordered_map<int, std::vector<int>>& adjacencyList
    ) {
        index[node] = nextIndex;
        lowLink[node] = nextIndex;
        nextIndex++;

        stack.push_back(node);
        onStack.insert(node);

        auto it = adjacencyList.find(node);

        if (it != adjacencyList.end()) {
            for (int neighbor : it->second) {

                // Neighbor has not been visited
                if (index.find(neighbor) == index.end()) {

                    strongConnect(neighbor, adjacencyList);

                    lowLink[node] = std::min(
                        lowLink[node],
                        lowLink[neighbor]
                    );
                }

                // Neighbor is still in the stack
                else if (onStack.find(neighbor) != onStack.end()) {

                    lowLink[node] = std::min(
                        lowLink[node],
                        index[neighbor]
                    );
                }
            }
        }

        // Found the root of an SCC
        if (lowLink[node] == index[node]) {

            std::vector<int> component;

            while (true) {

                int current = stack.back();
                stack.pop_back();

                onStack.erase(current);
                component.push_back(current);

                if (current == node) {
                    break;
                }
            }

            components.push_back(component);
        }
    }

public:
    const std::vector<std::vector<int>>& findSCCs(
        const Graph& graph
    ) {
        index.clear();
        lowLink.clear();
        onStack.clear();
        stack.clear();
        components.clear();

        nextIndex = 0;

        const auto& adjacencyList = graph.getAdjacencyList();
        const auto& events = graph.getEvents();

        for (const auto& pair : events) {

            int eventId = pair.first;

            if (index.find(eventId) == index.end()) {

                strongConnect(eventId, adjacencyList);
            }
        }

        return components;
    }
};

#endif
