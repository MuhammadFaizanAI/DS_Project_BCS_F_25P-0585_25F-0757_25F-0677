#include "../../include/ui/display.hpp"

#include <iostream>
using namespace std;

string DisplayUI::priorityLabel(int priority) {
    switch (priority) {
    case 1: return "WAR";
    case 2: return "HIJACK";
    case 3: return "CYBER";
    case 4: return "MISSING";
    case 5: return "FUEL";
    case 6: return "MEDICAL";
    case 7: return "WEATHER";
    case 8: return "MECHANICAL";
    default: return "NORMAL";
    }
}

void DisplayUI::displayRadarHeader(
    int tick,
    int maxTicks,
    int actionsRemaining,
    int credibility,
    int activeFlights,
    int pendingEmergencies,
    bool towerDegraded
) {
    int totalSeconds = tick * 30;
    int minutes = totalSeconds / 60;
    int seconds = totalSeconds % 60;

    cout << "\n+==============================================================+\n";
    cout << "|  TICK " << tick << " / " << maxTicks
         << "  |  Time: "
         << (minutes < 10 ? "0" : "") << minutes << ":"
         << (seconds < 10 ? "0" : "") << seconds
         << "  |  Actions: " << actionsRemaining << "/2\n";
    cout << "+==============================================================+\n";
    cout << "|  Credibility: " << credibility
         << "  |  Active Flights: " << activeFlights
         << "  |  Pending Emergencies: " << pendingEmergencies << '\n';
    if (towerDegraded) {
        cout << "|  [WARNING] CONTROL TOWER DEGRADED: Routing costs 2 actions!\n";
    }
    cout << "+==============================================================+\n";
}

void DisplayUI::displayRadarFlights(const Flight* head) {
    cout << "|  RADAR\n";
    if (head == nullptr) {
        cout << "|  (No active flights on radar)\n";
    }
    const Flight* current = head;
    while (current != nullptr) {
        cout << "|  [" << current->currentSector << "] "
             << current->callsign << " (" << current->aircraftType << ")"
             << " -> " << current->assignedRunway
             << " | Fuel: " << current->fuelRemaining
             << " | P" << current->priorityLevel
             << " (" << priorityLabel(current->priorityLevel) << ")"
             << " | " << current->status << '\n';
        current = current->next;
    }
    cout << "+==============================================================+\n";
}

void DisplayUI::displayEndModal(
    bool won,
    const string& commander,
    int credibility,
    int ticks,
    int flightsLanded,
    int emergenciesResolved,
    int crashes,
    int hijacks,
    int breaches,
    const string& failureCause
) {
    cout << "\n+==============================================================+\n";
    cout << (won ? "|                          YOU WIN                             |\n"
                 : "|                         GAME OVER                            |\n");
    cout << "+==============================================================+\n";
    cout << "  CRO:                   " << commander << '\n';
    cout << "  Final Credibility:     " << credibility << '\n';
    cout << "  Ticks Used:            " << ticks << '\n';
    cout << "  Flights Landed Safely: " << flightsLanded << '\n';
    cout << "  Emergencies Resolved:  " << emergenciesResolved << '\n';
    cout << "  Crashes:               " << crashes << '\n';
    cout << "  Hijacks:               " << hijacks << '\n';
    cout << "  Cyber Breaches:        " << breaches << '\n';
    if (!won && !failureCause.empty()) {
        cout << "  Failure Cause:         " << failureCause << '\n';
    }
    cout << "+==============================================================+\n";
}
