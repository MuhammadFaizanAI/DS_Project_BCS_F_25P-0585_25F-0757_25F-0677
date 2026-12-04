
#pragma once

#include "../models/crew.hpp"
#include "../models/flight.hpp"
#include "../data_structures/flight_linked_list.hpp"
#include "../data_structures/flight_hash_table.hpp"

#include <iostream>
#include <string>
using namespace std;

class Registration {
private:
    FlightLinkedList flights;
    FlightHashTable flightIndex;
    
    Crew* crewMembers;
    int crewCount;
    int crewCapacity;

public:

    Registration();
    ~Registration();

    bool addFlight(Flight* flight);
    bool removeFlight(const string& callsign);

    Flight* findFlight(const string& callsign);

    void updateAllFlights();
    void displayAllFlights() const;

    void addCrew(const Crew& crew);
    void displayAllCrew() const;

    Flight* getFirstFlight() const;

    void displayHashStats() const;
};
