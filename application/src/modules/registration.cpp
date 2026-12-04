

#include "../../include/modules/registration.hpp"
using namespace std;

Registration::Registration()
{
    crewCount = 0;
    crewCapacity = 50;
    crewMembers = new Crew[crewCapacity];
}

bool Registration::addFlight(Flight *flight)
{
    if (flight == nullptr)
        return false;

    // Insert into hash table first
    if (!flightIndex.insert(flight->callsign, flight))
        return false;

    // Insert into linked list
    flights.insertAtTail(flight);

    return true;
}

bool Registration::removeFlight(const string &callsign)
{

    Flight *flight = flightIndex.find(callsign);

    if (flight == nullptr)
        return false;

    // Remove from hash table first.
    if (!flightIndex.remove(callsign))
        return false;

    // Remove from linked list.
    Flight *removed = flights.removeFlight(callsign);

    if (removed == nullptr)
    {
        // This indicates an inconsistent registry.
        // Do not delete an object that the list did not return.
        return false;
    }

    delete removed;
    return true;
}

Flight *Registration::findFlight(const string &callsign)
{
    return flightIndex.find(callsign);
}

void Registration::updateAllFlights()
{
    flights.updateAllFlights();
}

void Registration::displayAllFlights() const
{
    flights.displayAllFlights();
}

void Registration::resizeCrew()
{
    int newCapacity = crewCapacity * 2;
    Crew *newCrew = new Crew[newCapacity];

    for (int i = 0; i < crewCount; i++)
        newCrew[i] = crewMembers[i];

    delete[] crewMembers;
    crewMembers = newCrew;
    crewCapacity = newCapacity;
}

void Registration::addCrew(const Crew &crew)
{
    if (crewCount >= crewCapacity)
        resizeCrew();

    crewMembers[crewCount++] = crew;
}

void Registration::displayAllCrew() const
{
    if (crewCount == 0)
    {
        cout << "\nNo crew members registered.\n";
        return;
    }

    for (int i = 0; i < crewCount; i++)
    {
        Crew &crew = crewMembers[i];
        cout << "\nEmployee ID: " << crew.employeeID;
        cout << "\nName: " << crew.name;
        cout << "\nRole: " << crew.role;
        cout << "\nAssigned Flight: "
             << crew.assignedCallsign;
        cout << "\n------------------------";
    }
    cout << '\n';
}

void Registration::displayHashStats() const
{
    flightIndex.displayStats();
}

Flight *Registration::getFirstFlight() const
{
    return flights.getHead();
}

int Registration::getFlightCount() const
{
    return flights.getLength();
}

void Registration::clear()
{
    flights.clear();
    flightIndex.clear();
    crewCount = 0;
}

Registration::~Registration()
{
    delete[] crewMembers;
}