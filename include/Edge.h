
#ifndef EDGE_H
#define EDGE_H

enum class RelationType {
    CAUSES,
    DEPENDS_ON,
    PREVENTS,
    TIME_TRAVEL
};

struct Edge {
    int source;
    int destination;

    RelationType type;
    double modificationCost;
    bool active;

    Edge(
        int source,
        int destination,
        RelationType type,
        double modificationCost = 1.0
    )
        : source(source),
          destination(destination),
          type(type),
          modificationCost(modificationCost),
          active(true) {
    }
};

#endif
