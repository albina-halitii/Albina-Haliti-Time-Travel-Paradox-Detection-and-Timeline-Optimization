
#ifndef EVENT_H
#define EVENT_H

#include <string>
#include <vector>

struct Event {
    int id;
    std::string name;
    int timestamp;
    std::string location;

    std::vector<std::string> affectedEntities;
    double modificationCost;
    bool active;

    Event(
        int id,
        const std::string& name,
        int timestamp,
        const std::string& location,
        double modificationCost
    )
        : id(id),
          name(name),
          timestamp(timestamp),
          location(location),
          modificationCost(modificationCost),
          active(true) {
    }
};

#endif
