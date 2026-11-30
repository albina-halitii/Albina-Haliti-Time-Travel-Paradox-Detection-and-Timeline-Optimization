#include "../include/Graph.h"
#include "../include/ParadoxDetector.h"
#include "../include/SCCDetector.h"
#include "../include/ParadoxAnalyzer.h"
#include "../include/TimelineOptimizer.h"
#include "../include/TimelineValidator.h"

#include <iostream>
#include <string>

int main() {

    Graph timeline;

    // ==========================================
    // CREATE HISTORICAL EVENTS
    // ==========================================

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


    // ==========================================
    // CREATE CAUSAL DEPENDENCIES
    // ==========================================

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
        Edge(3, 4, RelationType::TIME_TRAVEL, 4.0)
    );

    timeline.addEdge(
        Edge(4, 5, RelationType::PREVENTS, 3.0)
    );

    timeline.addEdge(
        Edge(5, 3, RelationType::TIME_TRAVEL, 1.0)
    );


    // ==========================================
    // DISPLAY ORIGINAL TIMELINE
    // ==========================================

    timeline.displayGraph();


    // ==========================================
    // CHRONOLOGICAL VALIDATION
    // ==========================================

    std::cout << "\n===== CHRONOLOGICAL VALIDATION =====\n";

    TimelineValidator validator;

    const auto validationIssues = validator.validate(timeline);

    if (validationIssues.empty()) {

        std::cout
            << "All CAUSES relationships are chronologically valid.\n";

    } else {

        std::cout << "Found "
                  << validationIssues.size()
                  << " invalid chronological dependencies:\n";

        for (const auto& issue : validationIssues) {

            std::cout << "- Event "
                      << issue.sourceEventId
                      << " (" << issue.sourceTimestamp << ") -> Event "
                      << issue.destinationEventId
                      << " (" << issue.destinationTimestamp << ")"
                      << " | CAUSES must point forward in time.\n";
        }
    }


    // ==========================================
    // STRONGLY CONNECTED COMPONENTS
    // ==========================================

    std::cout
        << "\n===== STRONGLY CONNECTED COMPONENTS =====\n";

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


    // ==========================================
    // PARADOX ANALYSIS
    // ==========================================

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

            std::cout << "\n\nCausal relationships involved:\n";

            for (const AnalyzedEdge& edge : finding.relationships) {

                std::string relationshipType;

                switch (edge.type) {

                    case RelationType::CAUSES:
                        relationshipType = "CAUSES";
                        break;

                    case RelationType::DEPENDS_ON:
                        relationshipType = "DEPENDS_ON";
                        break;

                    case RelationType::PREVENTS:
                        relationshipType = "PREVENTS";
                        break;

                    case RelationType::TIME_TRAVEL:
                        relationshipType = "TIME_TRAVEL";
                        break;
                }

                std::cout << "- Event " << edge.source
                          << " -> Event " << edge.destination
                          << " (" << relationshipType << ")"
                          << " | Edge index: " << edge.edgeIndex
                          << " | Modification cost: "
                          << edge.modificationCost << '\n';
            }

            std::cout << "\nTime travel relationship: "
                      << (finding.hasTimeTravel ? "YES" : "NO");

            std::cout << "\nPrevention relationship: "
                      << (finding.hasPrevention ? "YES" : "NO");

            if (finding.hasTimeTravel && finding.hasPrevention) {

                std::cout
                    << "\nClassification: Potential causal paradox\n";

            } else if (finding.hasTimeTravel) {

                std::cout
                    << "\nClassification: Potential temporal feedback loop\n";

            } else if (finding.hasPrevention) {

                std::cout
                    << "\nClassification: Potential prevention paradox\n";

            } else {

                std::cout
                    << "\nClassification: Ordinary causal cycle\n";
            }
        }
    }


    // ==========================================
    // TIMELINE OPTIMIZATION
    // ==========================================

    std::cout << "\n\n===== TIMELINE OPTIMIZATION =====\n";

    TimelineOptimizer optimizer;

    const auto repairs = optimizer.findBestRepairs(timeline);

    if (repairs.empty()) {

        std::cout
            << "No repairs needed. Timeline is already consistent.\n";

    } else {

        double totalCost = 0.0;

        std::cout << "\nRecommended repairs:\n";

        for (const Repair& repair : repairs) {

            std::cout << "- " << repair.description
                      << " | Cost: " << repair.cost
                      << '\n';

            totalCost += repair.cost;
        }

        std::cout << "\nTotal repair cost: "
                  << totalCost << '\n';


        // ======================================
        // APPLY SELECTED REPAIRS
        // ======================================

        for (const Repair& repair : repairs) {
            timeline.deactivateEdge(repair.targetId);
        }


        // ======================================
        // DISPLAY OPTIMIZED TIMELINE
        // ======================================

        std::cout << "\n===== OPTIMIZED TIMELINE =====\n";

        timeline.displayGraph();


        // ======================================
        // VERIFY OPTIMIZED TIMELINE
        // ======================================

        std::cout << "\n===== FINAL VALIDATION =====\n";

        ParadoxDetector finalDetector;

        bool hasCycles = finalDetector.detectCycle(timeline);

        const auto remainingIssues = validator.validate(timeline);

        if (!hasCycles && remainingIssues.empty()) {

            std::cout << "Timeline successfully optimized!\n";
            std::cout << "No causal cycles detected.\n";
            std::cout
                << "All CAUSES relationships are chronologically valid.\n";

        } else {

            std::cout << "Timeline is not fully consistent.\n";

            if (hasCycles) {
                std::cout << "A causal cycle still exists.\n";
            }

            if (!remainingIssues.empty()) {
                std::cout
                    << "Invalid chronological CAUSES dependencies remain:\n";

                for (const auto& issue : remainingIssues) {

                    std::cout << "- Event "
                              << issue.sourceEventId
                              << " -> Event "
                              << issue.destinationEventId
                              << '\n';
                }
            }
        }
    }

    return 0;
}
