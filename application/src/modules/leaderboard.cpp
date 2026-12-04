#include "../../include/modules/leaderboard.hpp"

#include <iostream>
#include <fstream>
#include <sstream>
#include <ctime>

using namespace std;

LeaderBoard::LeaderBoard() {
    eventCount = 0;
}

// --------------------------------------------------
// LOAD FLIGHTS
// Format:
// Callsign|Type|Airline|From|To|Passengers|Fuel|
// CurrentSector|AssignedRunway|Priority|ArrivalTick
// --------------------------------------------------

bool LeaderBoard::loadFlights(
    const string& filename,
    Registration& registry
) {
    ifstream file(filename);

    if (!file.is_open()) {
        cout << "Cannot open " << filename << '\n';
        return false;
    }

    string line;

    getline(file, line); // Skip header.

    int lineNumber = 1;

    while (getline(file, line)) {
        lineNumber++;

        if (line.empty())
            continue;

        string fields[11];
        stringstream ss(line);

        for (int i = 0; i < 11; i++) {
            if (!getline(ss, fields[i], '|')) {
                cout << "Invalid flight record at line "
                     << lineNumber << '\n';

                file.close();
                return false;
            }
        }

        Flight* flight = new Flight();

        flight->callsign = fields[0];
        flight->aircraftType = fields[1];
        flight->airline = fields[2];
        flight->origin = fields[3];
        flight->destination = fields[4];
        flight->currentSector = fields[7];
        flight->assignedRunway = fields[8];
        flight->status = "ACTIVE";

        try {
            flight->passengerCount = stoi(fields[5]);
            flight->fuelRemaining = stoi(fields[6]);
            flight->priorityLevel = stoi(fields[9]);
            flight->arrivalTick = stoi(fields[10]);
        }
        catch (...) {
            delete flight;
            cout << "Invalid number in flights.txt line "
                 << lineNumber << '\n';

            file.close();
            return false;
        }

        if (!registry.addFlight(flight)) {
            delete flight;
            cout << "Duplicate or invalid flight: "
                 << fields[0] << '\n';

            file.close();
            return false;
        }
    }

    file.close();

    cout << "Flights loaded successfully.\n";
    return true;
}

// --------------------------------------------------
// LOAD CREW
// Format:
// EmployeeID|Name|Role|AssignedCallsign
// --------------------------------------------------

bool LeaderBoard::loadCrew(
    const string& filename,
    Registration& registry
) {
    ifstream file(filename);

    if (!file.is_open()) {
        cout << "Cannot open " << filename << '\n';
        return false;
    }

    string line;
    getline(file, line); // Skip header.

    while (getline(file, line)) {
        if (line.empty())
            continue;

        string fields[4];
        stringstream ss(line);

        for (int i = 0; i < 4; i++) {
            if (!getline(ss, fields[i], '|')) {
                cout << "Invalid crew record.\n";
                file.close();
                return false;
            }
        }

        Crew crew;

        crew.employeeID = fields[0];
        crew.name = fields[1];
        crew.role = fields[2];
        crew.assignedCallsign = fields[3];

        registry.addCrew(crew);
    }

    file.close();

    cout << "Crew loaded successfully.\n";
    return true;
}

// --------------------------------------------------
// LOAD AIRSPACE
// SpaceGraph already implements loadFromFile().
// --------------------------------------------------

bool LeaderBoard::loadAirspace(
    const string& filename,
    SpaceGraph& graph
) {
    return graph.loadFromFile(filename);
}

// --------------------------------------------------
// LOAD SCENARIO
//
// SPAWN format:
// Tick|SPAWN|Callsign|Type|Airline|From|To|Passengers|
// Fuel|CurrentSector|Runway|Priority|ArrivalTick
//
// Incident format:
// Tick|HIJACK|Callsign
// Tick|CYBER|Sector
// Tick|FUEL|Callsign
// Tick|MISSING|LastKnownSector
// Tick|WAR|Callsign
// --------------------------------------------------

bool LeaderBoard::loadScenario(const string& filename) {
    ifstream file(filename);

    if (!file.is_open()) {
        cout << "Cannot open " << filename << '\n';
        return false;
    }

    eventCount = 0;

    string line;
    getline(file, line); // Skip header.

    int lineNumber = 1;

    while (getline(file, line)) {
        lineNumber++;

        if (line.empty())
            continue;

        if (eventCount >= 100) {
            cout << "Scenario capacity exceeded.\n";
            file.close();
            return false;
        }

        string fields[13];
        stringstream ss(line);

        int count = 0;

        while (count < 13 && getline(ss, fields[count], '|')) {
            count++;
        }

        if (count < 3) {
            cout << "Invalid scenario line "
                 << lineNumber << '\n';

            file.close();
            return false;
        }

        ScenarioEvent event;

        try {
            event.tick = stoi(fields[0]);
        }
        catch (...) {
            cout << "Invalid scenario tick at line "
                 << lineNumber << '\n';

            file.close();
            return false;
        }

        event.type = fields[1];
        event.target = fields[2];

        if (event.type == "SPAWN") {
            if (count != 13) {
                cout << "SPAWN requires 13 fields at line "
                     << lineNumber << '\n';

                file.close();
                return false;
            }

            event.target = fields[2];
            event.aircraftType = fields[3];
            event.airline = fields[4];
            event.origin = fields[5];
            event.destination = fields[6];

            try {
                event.passengers = stoi(fields[7]);
                event.fuel = stoi(fields[8]);
                event.priority = stoi(fields[11]);
                event.arrivalTick = stoi(fields[12]);
            }
            catch (...) {
                cout << "Invalid SPAWN number at line "
                     << lineNumber << '\n';

                file.close();
                return false;
            }

            event.sector = fields[9];
            event.runway = fields[10];
        }

        events[eventCount++] = event;
    }

    file.close();

    cout << eventCount << " scenario events loaded.\n";
    return true;
}

int LeaderBoard::getScenarioCount() const {
    return eventCount;
}

ScenarioEvent LeaderBoard::getScenarioEvent(int index) const {
    if (index < 0 || index >= eventCount)
        return ScenarioEvent();

    return events[index];
}

// --------------------------------------------------
// SAVE RESULT
// Required format:
// #|CRO|Result|Cred|Ticks|Crash|Hijack|Breach|Date
// --------------------------------------------------

bool LeaderBoard::saveResult(
    const string& filename,
    const string& commander,
    const string& result,
    int credibility,
    int ticks,
    int crashes,
    int hijacks,
    int breaches
) {
    ofstream file(filename, ios::app);

    if (!file.is_open()) {
        cout << "Cannot open leaderboard file.\n";
        return false;
    }

    time_t now = time(nullptr);
    tm* localTime = localtime(&now);

    char date[20];

    strftime(
        date,
        sizeof(date),
        "%d-%m-%y",
        localTime
    );

    // Determine the next record number.
    ifstream input(filename);

    int recordNumber = 0;
    string line;

    while (getline(input, line)) {
        if (!line.empty() && line[0] != '#')
            recordNumber++;
    }

    input.close();

    file << recordNumber + 1 << '|'
         << commander << '|'
         << result << '|'
         << credibility << '|'
         << ticks << '|'
         << crashes << '|'
         << hijacks << '|'
         << breaches << '|'
         << date << '\n';

    file.close();

    return true;
}

// --------------------------------------------------
// DISPLAY LEADERBOARD
// --------------------------------------------------

void LeaderBoard::displayLeaderboard(
    const string& filename
) const {
    ifstream file(filename);

    if (!file.is_open()) {
        cout << "Cannot open leaderboard.\n";
        return;
    }

    string line;

    cout << "\n========== LEADERBOARD ==========\n";

    while (getline(file, line)) {
        cout << line << '\n';
    }

    cout << "=================================\n";

    file.close();
}