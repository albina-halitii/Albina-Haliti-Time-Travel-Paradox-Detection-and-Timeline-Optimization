#ifndef TIMELINE_VALIDATOR_H
#define TIMELINE_VALIDATOR_H

#include "Graph.h"

#include <vector>

struct TimelineValidationIssue {
    int edgeIndex;
    int sourceEventId;
    int destinationEventId;
    int sourceTimestamp;
    int destinationTimestamp;
};

class TimelineValidator {
public:

    std::vector<TimelineValidationIssue> validate(
        const Graph& graph
    ) const {

        std::vector<TimelineValidationIssue> issues;

        const auto& events = graph.getEvents();
        const auto& edges = graph.getEdges();

        for (std::size_t i = 0; i < edges.size(); i++) {

            const Edge& edge = edges[i];

            // Ignore inactive edges
            if (!edge.active) {
                continue;
            }

            // Only CAUSES relationships must point forward
            if (edge.type != RelationType::CAUSES) {
                continue;
            }

            auto source = events.find(edge.source);
            auto destination = events.find(edge.destination);

            // Ignore edges with missing endpoints.
            // Graph::addEdge already prevents these normally.
            if (source == events.end() ||
                destination == events.end()) {
                continue;
            }

            int sourceTimestamp = source->second.timestamp;
            int destinationTimestamp = destination->second.timestamp;

            // A causal dependency must point strictly forward
            if (sourceTimestamp >= destinationTimestamp) {

                TimelineValidationIssue issue;

                issue.edgeIndex = static_cast<int>(i);
                issue.sourceEventId = edge.source;
                issue.destinationEventId = edge.destination;
                issue.sourceTimestamp = sourceTimestamp;
                issue.destinationTimestamp = destinationTimestamp;

                issues.push_back(issue);
            }
        }

        return issues;
    }
};

#endif
