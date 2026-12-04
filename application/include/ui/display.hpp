#pragma once

#include "../models/flight.hpp"
#include <string>

class DisplayUI {
public:
    static std::string priorityLabel(int priority);
    static void displayRadarHeader(
        int tick,
        int maxTicks,
        int actionsRemaining,
        int credibility,
        int activeFlights,
        int pendingEmergencies,
        bool towerDegraded
    );
    static void displayRadarFlights(const Flight* head);
    static void displayEndModal(
        bool won,
        const std::string& commander,
        int credibility,
        int ticks,
        int flightsLanded,
        int emergenciesResolved,
        int crashes,
        int hijacks,
        int breaches,
        const std::string& failureCause
    );
};
