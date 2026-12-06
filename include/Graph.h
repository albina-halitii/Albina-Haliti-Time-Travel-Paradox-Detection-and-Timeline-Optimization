
#ifndef GRAPH_H
#define GRAPH_H

#include "Event.h"
#include "Edge.h"

#include <vector>
#include <unordered_map>
#include <iostream>
#include <algorithm>
#include <cmath>

class Graph {
private:
    std::unordered_map<int, Event> events;
    std::vector<Edge> edges;

    // Stores neighboring vertex IDs for cycle detection
    std::unordered_map<int, std::vector<int>> adjacencyList;

    // Stores the indices of active outgoing edges
    std::unordered_map<int, std::vector<int>> outgoingEdgeIndices;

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
        outgoingEdgeIndices[event.id] = {};
    }

    // Add a causal relationship
    void addEdge(const Edge& edge) {

        if (events.find(edge.source) == events.end() ||
            events.find(edge.destination) == events.end()) {

            std::cout << "Error: Event does not exist."
                      << std::endl;
            return;
        }

        // Modification costs must be finite and nonnegative
        if (!std::isfinite(edge.modificationCost) ||
            edge.modificationCost < 0.0) {

            std::cout << "Error: Modification cost must be "
                      << "finite and nonnegative."
                      << std::endl;
            return;
        }

        // Store the new edge and obtain its index
        int edgeIndex = static_cast<int>(edges.size());

        edges.push_back(edge);

        if (edge.active) {
            adjacencyList[edge.source].push_back(
                edge.destination
            );

            outgoingEdgeIndices[edge.source].push_back(
                edgeIndex
            );
        }
    }

    // Rebuild both adjacency structures from active edges
    void rebuildAdjacencyList() {

        adjacencyList.clear();
        outgoingEdgeIndices.clear();

        for (const auto& pair : events) {
            adjacencyList[pair.first] = {};
            outgoingEdgeIndices[pair.first] = {};
        }

        for (int i = 0; i < static_cast<int>(edges.size()); i++) {

            const Edge& edge = edges[i];

            if (edge.active) {

                adjacencyList[edge.source].push_back(
                    edge.destination
                );

                outgoingEdgeIndices[edge.source].push_back(i);
            }
        }
    }

    // Deactivate one edge without rebuilding adjacency structures
    void deactivateEdge(int edgeIndex) {

        if (edgeIndex < 0 ||
            edgeIndex >= static_cast<int>(edges.size())) {
            return;
        }

        if (!edges[edgeIndex].active) {
            return;
        }

        int source = edges[edgeIndex].source;
        int destination = edges[edgeIndex].destination;

        // Mark edge as inactive
        edges[edgeIndex].active = false;

        // Remove one matching destination from the regular adjacency list
        auto& neighbors = adjacencyList[source];

        auto neighborIt = std::find(
            neighbors.begin(),
            neighbors.end(),
            destination
        );

        if (neighborIt != neighbors.end()) {
            neighbors.erase(neighborIt);
        }

        // Remove this exact edge index
        auto& edgeIndices = outgoingEdgeIndices[source];

        auto edgeIt = std::find(
            edgeIndices.begin(),
            edgeIndices.end(),
            edgeIndex
        );

        if (edgeIt != edgeIndices.end()) {
            edgeIndices.erase(edgeIt);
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

        // Restore both adjacency structures
        adjacencyList[source].push_back(destination);

        outgoingEdgeIndices[source].push_back(edgeIndex);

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

    // Return the regular adjacency list
    const std::unordered_map<int, std::vector<int>>&
    getAdjacencyList() const {
        return adjacencyList;
    }

    // Return active outgoing edge indices for a vertex
    const std::vector<int>& getOutgoingEdgeIndices(
        int vertex
    ) const {

        static const std::vector<int> empty;

        auto it = outgoingEdgeIndices.find(vertex);

        if (it == outgoingEdgeIndices.end()) {
            return empty;
        }

        return it->second;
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
