
#include "../include/Graph.h"
#include "../include/ParadoxDetector.h"
#include "../include/SCCDetector.h"
#include "../include/ParadoxAnalyzer.h"
#include "../include/TimelineOptimizer.h"

#include <iostream>

int main() {

    Graph timeline;

    // Create historical events

    timeline.addEvent(
        Event(1, "Person is born", 1900, "London", 10)
    );

    timeline.addEvent(
        Event(2, "Person grows up", 1920, "London", 5)
    );

    timeline.addEvent(
        Event(3, "Person travels through time", 2000, "London", 8)
    );

    timeline.addEvent(
        Event(4, "Person changes the past", 1950, "London", 6)
    );

    timeline.addEvent(
        Event(5, "Person prevents an event", 1960, "London", 4)
    );


    // Create causal dependencies

    timeline.addEdge(
        Edge(1, 2, RelationType::CAUSES, 10.0)
    );

    timeline.addEdge(
        Edge(2, 3, RelationType::CAUSES, 5.0)
    );

    timeline.addEdge(
        Edge(3, 1, RelationType::TIME_TRAVEL, 2.0)
    );

    timeline.addEdge(
        Edge(3, 4, RelationType::CAUSES, 4.0)
    );

    timeline.addEdge(
        Edge(4, 5, RelationType::CAUSES, 3.0)
    );

    timeline.addEdge(
        Edge(5, 3, RelationType::TIME_TRAVEL, 1.0)
    );


    // Display original timeline

    timeline.displayGraph();


    // Find Strongly Connected Components using Tarjan's algorithm

    std::cout << "\n===== STRONGLY CONNECTED COMPONENTS =====\n";

    SCCDetector sccDetector;

    const auto& components = sccDetector.findSCCs(timeline);

    int componentNumber = 1;

    for (const auto& component : components) {

        std::cout << "SCC " << componentNumber << ": { ";

        for (int eventId : component) {
            std::cout << eventId << " ";
        }

        std::cout << "}\n";

        componentNumber++;
    }


    // Analyze detected cycles

    std::cout << "\n===== PARADOX ANALYSIS =====\n";

    ParadoxAnalyzer analyzer;

    const auto findings = analyzer.analyze(timeline, components);

    if (findings.empty()) {

        std::cout << "No cyclic components found.\n";

    } else {

        for (const auto& finding : findings) {

            std::cout << "\nEvents involved: ";

            for (int eventId : finding.eventIds) {
                std::cout << eventId << " ";
            }

            std::cout << "\nTime travel relationship: "
                      << (finding.hasTimeTravel ? "YES" : "NO");

            std::cout << "\nPrevention relationship: "
                      << (finding.hasPrevention ? "YES" : "NO");

            if (finding.hasTimeTravel && finding.hasPrevention) {

                std::cout << "\nClassification: Potential causal paradox\n";

            } else if (finding.hasTimeTravel) {

                std::cout << "\nClassification: Potential temporal feedback loop\n";

            } else if (finding.hasPrevention) {

                std::cout << "\nClassification: Potential prevention paradox\n";

            } else {

                std::cout << "\nClassification: Ordinary causal cycle\n";
            }
        }
    }


    // Timeline Optimization

    std::cout << "\n\n===== TIMELINE OPTIMIZATION =====\n";

    TimelineOptimizer optimizer;

    const auto repairs = optimizer.findBestRepairs(timeline);

    if (repairs.empty()) {

        std::cout << "No repairs needed. Timeline is already consistent.\n";

    } else {

        double totalCost = 0.0;

        std::cout << "\nRecommended repairs:\n";

        for (const Repair& repair : repairs) {

            std::cout << "- " << repair.description
                      << " | Cost: " << repair.cost
                      << std::endl;

            totalCost += repair.cost;
        }

        std::cout << "\nTotal repair cost: "
                  << totalCost << std::endl;


        // Apply all selected repairs

        for (const Repair& repair : repairs) {
            timeline.deactivateEdge(repair.targetId);
        }

        // Display optimized timeline

        std::cout << "\n===== OPTIMIZED TIMELINE =====\n";

        timeline.displayGraph();


        // Verify optimized timeline

        ParadoxDetector finalDetector;

        if (finalDetector.detectCycle(timeline)) {

            std::cout << "\nA cycle still exists!\n";

        } else {

            std::cout << "\nTimeline successfully optimized!\n";
            std::cout << "No causal cycles detected.\n";
        }
    }

    return 0;
}
