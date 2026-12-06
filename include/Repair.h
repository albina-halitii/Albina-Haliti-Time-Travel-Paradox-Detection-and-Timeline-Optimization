#ifndef REPAIR_H
#define REPAIR_H

#include <string>

enum class RepairType {
    REMOVE_EDGE,
    MODIFY_EVENT,
    DELAY_EVENT,
    CANCEL_TIME_TRAVEL
};

struct Repair {
    RepairType type;
    int targetId;
    double cost;
    std::string description;

    Repair(
        RepairType type,
        int targetId,
        double cost,
        const std::string& description
    )
        : type(type),
          targetId(targetId),
          cost(cost),
          description(description) {
    }
};

#endif