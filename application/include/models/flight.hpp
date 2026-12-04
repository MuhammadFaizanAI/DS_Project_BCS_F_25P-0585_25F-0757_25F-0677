
#pragma once

#include <string>
using namespace std;

struct Flight
{
    // Flight information
    string callsign;
    string aircraftType;
    string airline;
    string origin;
    string destination;

    int passengerCount;
    int fuelRemaining;

    string currentSector;
    string assignedRunway;
    string status;

    int arrivalTick;
    int priorityLevel;

    // Simulation state tracking
    int emergencyStartTick;
    bool clearedForLanding;
    bool rerouted;

    // Linked list connection
    Flight *next;

    Flight()
    {
        passengerCount = 0;
        fuelRemaining = 0;
        arrivalTick = 0;
        priorityLevel = 9;
        emergencyStartTick = -1;
        clearedForLanding = false;
        rerouted = false;
        next = nullptr;
    }
};
