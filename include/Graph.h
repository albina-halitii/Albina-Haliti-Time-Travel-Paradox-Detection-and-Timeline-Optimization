
#ifndef GRAPH_H
#define GRAPH_H

#include "Event.h"
#include "Edge.h"

#include <vector>
#include <unordered_map>
#include <iostream>

class Graph {
private:
    std::unordered_map<int, Event> events;
    std::vector<Edge> edges;

    std::unordered_map<int, std::vector<int>> adjacencyList;

public:

    void addEvent(const Event& event) {
        if (events.find(event.id) != events.end()) {
            std::cout << "Event ID already exists: "
                      << event.id << std::endl;
            return;
        }

        events.emplace(event.id, event);
        adjacencyList[event.id] = {};
    }

   void addEdge(const Edge& edge) {
    if (events.find(edge.source) == events.end() ||
        events.find(edge.destination) == events.end()) {

        std::cout << "Error: Event does not exist."
                  << std::endl;
        return;
    }

    edges.push_back(edge);

    if (edge.active) {
        adjacencyList[edge.source].push_back(edge.destination);
    }
}

void rebuildAdjacencyList() {
    adjacencyList.clear();

    for (const auto& pair : events) {
        adjacencyList[pair.first] = {};
    }

    for (const Edge& edge : edges) {
        if (edge.active) {
            adjacencyList[edge.source].push_back(edge.destination);
        }
    }
}

void deactivateEdge(int edgeIndex) {
    if (edgeIndex < 0 ||
        edgeIndex >= static_cast<int>(edges.size())) {
        return;
    }

    edges[edgeIndex].active = false;
    rebuildAdjacencyList();
}

    const std::unordered_map<int, Event>& getEvents() const {
        return events;
    }

    const std::vector<Edge>& getEdges() const {
        return edges;
    }

    const std::unordered_map<int, std::vector<int>>&
    getAdjacencyList() const {
        return adjacencyList;
    }

    void displayGraph() const {

        std::cout << "\n===== HISTORICAL EVENTS =====\n";

        for (const auto& pair : events) {
            const Event& event = pair.second;

            std::cout << "Event " << event.id
                      << ": " << event.name
                      << " (" << event.timestamp << ")"
                      << std::endl;
        }

        std::cout << "\n===== CAUSAL DEPENDENCIES =====\n";

      for (const Edge& edge : edges) {
    if (!edge.active) {
        continue;
    }

    std::cout << edge.source
              << " -> "
              << edge.destination
              << std::endl;
}
    }
};

#endif
