
#ifndef GRAPH_H
#define GRAPH_H

#include "Event.h"
#include "Edge.h"

#include <vector>
#include <unordered_map>
#include <iostream>
#include <algorithm>

class Graph {
private:
    std::unordered_map<int, Event> events;
    std::vector<Edge> edges;
    std::unordered_map<int, std::vector<int>> adjacencyList;

public:

    // Add a historical event
    void addEvent(const Event& event) {
        if (events.find(event.id) != events.end()) {
            std::cout << "Event ID already exists: "
                      << event.id << std::endl;
            return;
        }

        events.emplace(event.id, event);
        adjacencyList[event.id] = {};
    }

    // Add a causal relationship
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

    // Rebuild the adjacency list from active edges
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

    // Deactivate one edge without rebuilding the entire adjacency list
    void deactivateEdge(int edgeIndex) {
        if (edgeIndex < 0 ||
            edgeIndex >= static_cast<int>(edges.size())) {
            return;
        }

        // Do nothing if already inactive
        if (!edges[edgeIndex].active) {
            return;
        }

        int source = edges[edgeIndex].source;
        int destination = edges[edgeIndex].destination;

        // Mark the edge as inactive
        edges[edgeIndex].active = false;

        // Find the source vertex's adjacency list
        auto& neighbors = adjacencyList[source];

        // Remove only one occurrence.
        // This preserves parallel edges.
        auto it = std::find(
            neighbors.begin(),
            neighbors.end(),
            destination
        );

        if (it != neighbors.end()) {
            neighbors.erase(it);
        }
    }
    // Reactivate one edge
void activateEdge(int edgeIndex) {
    if (edgeIndex < 0 ||
        edgeIndex >= static_cast<int>(edges.size())) {
        return;
    }

    if (edges[edgeIndex].active) {
        return;
    }

    int source = edges[edgeIndex].source;
    int destination = edges[edgeIndex].destination;

    adjacencyList[source].push_back(destination);
    edges[edgeIndex].active = true;
}

    // Return all historical events
    const std::unordered_map<int, Event>& getEvents() const {
        return events;
    }

    // Return all edges
    const std::vector<Edge>& getEdges() const {
        return edges;
    }

    // Return the adjacency list
    const std::unordered_map<int, std::vector<int>>&
    getAdjacencyList() const {
        return adjacencyList;
    }

    // Display the graph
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

