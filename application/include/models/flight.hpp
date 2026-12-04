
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

    // Linked list connection
    Flight *next;

    Flight()
    {
        passengerCount = 0;
        fuelRemaining = 0;
        arrivalTick = 0;
        priorityLevel = 0;
        next = nullptr;
    }
};
