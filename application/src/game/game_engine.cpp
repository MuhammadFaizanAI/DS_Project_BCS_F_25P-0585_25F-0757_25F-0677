#include "../../include/game/game_engine.hpp"
#include "../../include/ui/menu.hpp"
#include "../../include/ui/display.hpp"

#include <fstream>
#include <sstream>
#include <iostream>
#include <string>

using namespace std;

// --------------------------------------------------
// DATA DIRECTORY
// --------------------------------------------------

#ifndef MAYDAY_DATA_DIR
#define MAYDAY_DATA_DIR "data"
#endif

static string getDataPath(const string& filename)
{
    string localData = "data/" + filename;
    ifstream checkLocal(localData);
    if (checkLocal.is_open())
    {
        checkLocal.close();
        return localData;
    }

    string appData = "application/data/" + filename;
    ifstream checkApp(appData);
    if (checkApp.is_open())
    {
        checkApp.close();
        return appData;
    }

    return string(MAYDAY_DATA_DIR) + "/" + filename;
}

// --------------------------------------------------
// CONSTRUCTOR / DESTRUCTOR / RESET
// --------------------------------------------------

GameEngine::GameEngine()
    : radar(graph),
      routeFinder(graph),
      radarMST(graph),
      missingHead(nullptr)
{
    resetSession();
}

GameEngine::~GameEngine()
{
    clearMissingFlights();
}

void GameEngine::clearMissingFlights()
{
    MissingFlightNode* cur = missingHead;
    while (cur != nullptr)
    {
        MissingFlightNode* nextNode = cur->next;
        delete cur;
        cur = nextNode;
    }
    missingHead = nullptr;
}

void GameEngine::resetSession()
{
    registry.clear();
    landing.clear();
    history.clear();
    bst.destroyTree();
    avl.destroyTree();
    graph.reset();
    clearMissingFlights();

    activeCyber = CyberAlert();

    currentTick = 0;
    maxTicks = 30;
    credibility = 100;
    actionsRemaining = 2;

    crashes = 0;
    hijacks = 0;
    breaches = 0;
    flightsLanded = 0;
    emergenciesResolved = 0;

    nextScenarioEvent = 0;

    gameOver = false;
    won = false;
    failureCause.clear();
}

// --------------------------------------------------
// HELPERS
// --------------------------------------------------

void GameEngine::trimString(string& s)
{
    while (!s.empty() && (s.front() == ' ' || s.front() == '\t'))
        s.erase(0, 1);

    while (!s.empty() &&
           (s.back() == ' ' || s.back() == '\t' || s.back() == '\r' || s.back() == '\n'))
        s.pop_back();
}

string GameEngine::promptLine(const string& label)
{
    cout << label;
    string line;
    getline(cin >> ws, line);
    trimString(line);
    return line;
}

bool GameEngine::isEmergencyRunway(const string& runway)
{
    return (runway.find("09") != string::npos || runway.find("12") != string::npos);
}

void GameEngine::addCredibility(int delta)
{
    credibility += delta;
    if (credibility > 200)
        credibility = 200;
}

void GameEngine::applyPenalty(int basePenalty)
{
    int extra = activeCyber.towerDegraded ? 5 : 0;
    credibility -= (basePenalty + extra);

    if (credibility <= 0)
    {
        credibility = 0;
        triggerLoss("Credibility reached zero.");
    }
}

void GameEngine::triggerLoss(const string& cause)
{
    if (!gameOver)
    {
        gameOver = true;
        won = false;
        failureCause = cause;
    }
}

// --------------------------------------------------
// LOAD ALL REQUIRED DATA
// --------------------------------------------------

void GameEngine::loadRules()
{
    ifstream rulesFile(getDataPath("rules.txt"));

    if (!rulesFile.is_open())
    {
        cout << "[ATC Warning] Cannot open rules.txt. Using default rules.\n";
        return;
    }

    string line;

    while (getline(rulesFile, line))
    {
        trimString(line);
        size_t separator = line.find('=');

        if (separator == string::npos)
            continue;

        string key = line.substr(0, separator);
        string value = line.substr(separator + 1);

        trimString(key);
        trimString(value);

        try
        {
            if (key == "Max Ticks")
                maxTicks = stoi(value);
            else if (key == "Starting Credibility")
                credibility = stoi(value);
        }
        catch (...)
        {
            cout << "[ATC Warning] Invalid rule value ignored: " << line << '\n';
        }
    }

    rulesFile.close();
}

bool GameEngine::loadGameData()
{
    cout << "\nLoading MayDay-404 data...\n";

    if (!persistence.loadFlights(getDataPath("flights.txt"), registry))
        return false;

    if (!persistence.loadCrew(getDataPath("crew.txt"), registry))
        return false;

    if (!persistence.loadAirspace(getDataPath("airspace.txt"), graph))
        return false;

    if (!persistence.loadScenario(getDataPath("scenario.txt")))
        return false;

    loadRules();

    // Insert initial flights into the BST, AVL and landing structures.
    Flight* current = registry.getFirstFlight();

    while (current != nullptr)
    {
        bst.insert(current);
        avl.insert(current);

        if (current->priorityLevel != 9)
            current->emergencyStartTick = 0;

        if (current->priorityLevel == 9)
            landing.enqueueNormal(current);
        else
            landing.insertEmergency(current);

        current = current->next;
    }

    cout << "\nAll initial data loaded.\n";
    return true;
}

// --------------------------------------------------
// DISPLAY GAME MENU & STATUS
// --------------------------------------------------

void GameEngine::displayMenu() const
{
    DisplayUI::displayRadarHeader(
        currentTick,
        maxTicks,
        actionsRemaining,
        credibility,
        registry.getFlightCount(),
        landing.getEmergencyCount(),
        activeCyber.towerDegraded
    );
    DisplayUI::displayRadarFlights(registry.getFirstFlight());
    MenuUI::displayGameMenu(getDataPath("gamemenu.txt"));
    cout << "Choice: ";
}

void GameEngine::displayStatus() const
{
    cout << "\n========== CURRENT STATUS ==========\n";
    cout << "Tick: " << currentTick << " / " << maxTicks << '\n';
    cout << "Credibility: " << credibility << '\n';
    cout << "Flights landed: " << flightsLanded << '\n';
    cout << "Emergencies resolved: " << emergenciesResolved << '\n';
    cout << "Crashes: " << crashes << '\n';
    cout << "Hijacks: " << hijacks << '\n';
    cout << "Cyber breaches: " << breaches << '\n';
    cout << "====================================\n";
}

void GameEngine::displayFlights() const
{
    cout << "\n========== FLIGHTS ==========\n";

    Flight* current = registry.getFirstFlight();

    if (current == nullptr)
    {
        cout << "No registered flights.\n";
        return;
    }

    while (current != nullptr)
    {
        cout << "\nCallsign: " << current->callsign;
        cout << "\nAircraft: " << current->aircraftType;
        cout << "\nSector: " << current->currentSector;
        cout << "\nRunway: " << current->assignedRunway;
        cout << "\nFuel: " << current->fuelRemaining;
        cout << "\nPriority: " << current->priorityLevel;
        cout << "\nStatus: " << current->status;
        cout << "\n----------------------------\n";

        current = current->next;
    }
}

// --------------------------------------------------
// MISSING FLIGHT LIST MANAGEMENT
// --------------------------------------------------

void GameEngine::addMissingFlightRecord(const string& target, int tick)
{
    MissingFlightNode* node = new MissingFlightNode();
    node->spawnTick = tick;

    if (target == "Restricted Zone" || target == "MH370")
    {
        node->callsign = "MH370";
        node->lastKnownSector = "Restricted Zone";
        node->tickWindow = 6;
        node->credThreshold = 63;
    }
    else if (target == "Syntax Sector (West)" || target == "PK404")
    {
        node->callsign = "PK404";
        node->lastKnownSector = "Syntax Sector (West)";
        node->tickWindow = 9;
        node->credThreshold = 54;
    }
    else if (target == "Cache Fly (East)" || target == "FT739")
    {
        node->callsign = "FT739";
        node->lastKnownSector = "Cache Fly (East)";
        node->tickWindow = 13;
        node->credThreshold = 40;
    }
    else
    {
        node->callsign = graph.hasSector(target) ? "GA542" : target;
        node->lastKnownSector = graph.hasSector(target) ? target : "Air Segment (North)";
        node->tickWindow = 15;
        node->credThreshold = 38;
    }

    node->next = missingHead;
    missingHead = node;

    cout << "\n+--------------------------------------------------------------+\n";
    cout << "| *** MISSING FLIGHT (Squawk 7600) ***                         |\n";
    cout << "| Flight " << node->callsign << " lost radar contact over "
         << node->lastKnownSector << '\n';
    cout << "| BFS search window: " << node->tickWindow
         << " ticks | Credibility threshold: " << node->credThreshold << '\n';
    cout << "+--------------------------------------------------------------+\n";
}

MissingFlightNode* GameEngine::findMissingFlight(const string& key) const
{
    MissingFlightNode* cur = missingHead;
    while (cur != nullptr)
    {
        if (cur->callsign == key || cur->lastKnownSector == key)
            return cur;
        cur = cur->next;
    }
    return nullptr;
}

bool GameEngine::removeMissingFlight(const string& key)
{
    MissingFlightNode* cur = missingHead;
    MissingFlightNode* prev = nullptr;

    while (cur != nullptr)
    {
        if (cur->callsign == key || cur->lastKnownSector == key)
        {
            if (prev == nullptr)
                missingHead = cur->next;
            else
                prev->next = cur->next;

            delete cur;
            return true;
        }
        prev = cur;
        cur = cur->next;
    }

    return false;
}

// --------------------------------------------------
// PROCESS SCENARIO EVENTS
// --------------------------------------------------

void GameEngine::processScenarioEvents()
{
    while (nextScenarioEvent < persistence.getScenarioCount())
    {
        ScenarioEvent event = persistence.getScenarioEvent(nextScenarioEvent);

        if (event.tick > currentTick)
            break;

        nextScenarioEvent++;

        cout << "\n[SCENARIO EVENT] " << event.type << " : " << event.target << '\n';

        if (event.type == "SPAWN")
        {
            Flight* flight = new Flight();
            flight->callsign = event.target;
            flight->aircraftType = event.aircraftType;
            flight->airline = event.airline;
            flight->origin = event.origin;
            flight->destination = event.destination;
            flight->passengerCount = event.passengers;
            flight->fuelRemaining = event.fuel;
            flight->currentSector = event.sector;
            flight->assignedRunway = event.runway;
            flight->priorityLevel = event.priority;
            flight->arrivalTick = event.arrivalTick;
            flight->status = "ACTIVE";

           if (flight->priorityLevel != 9 && flight->priorityLevel != 1)
                {
                    flight->emergencyStartTick = currentTick;
                }

            if (!registry.addFlight(flight))
            {
                delete flight;
                cout << "[ATC Error] Could not register spawned flight.\n";
                continue;
            }

            bst.insert(flight);
            avl.insert(flight);

            if (flight->priorityLevel == 9)
                landing.enqueueNormal(flight);
            else
                landing.insertEmergency(flight);

            cout << "New flight registered: " << flight->callsign << '\n';
        }
        else if (event.type == "HIJACK")
        {
            Flight* flight = registry.findFlight(event.target);

            if (flight != nullptr && flight->status != "CRASHED")
            {
                flight->priorityLevel = 2;
                flight->status = "HIJACKED";
                flight->emergencyStartTick = currentTick;

                cout << "*** MAYDAY MAYDAY MAYDAY *** Suspected hijack on "
                     << flight->callsign << " (Window: 3 ticks)\n";
            }
        }
        else if (event.type == "CYBER")
        {
            activeCyber.active = true;
            activeCyber.sector = event.target;
            activeCyber.startTick = currentTick;
            activeCyber.corridorDisabled = false;
            activeCyber.towerDegraded = false;

            cout << "*** CYBER ALERT *** Intrusion reported in "
                 << event.target << " (Counter with [11] within 2 ticks!)\n";
        }
        else if (event.type == "FUEL")
        {
            Flight* flight = registry.findFlight(event.target);

            if (flight != nullptr && flight->status != "CRASHED")
            {
                flight->priorityLevel = 5;
                flight->status = "BINGO_FUEL";
                flight->emergencyStartTick = currentTick;

                cout << "*** PAN-PAN *** Fuel emergency for "
                     << flight->callsign << " (Window: 5 ticks)\n";
            }
        }
        else if (event.type == "MEDICAL")
        {
            Flight* flight = registry.findFlight(event.target);

            if (flight != nullptr && flight->status != "CRASHED")
            {
                flight->priorityLevel = 6;
                flight->status = "MEDICAL";
                flight->emergencyStartTick = currentTick;

                cout << "*** MAYDAY *** Medical emergency on "
                     << flight->callsign << " (Window: 4 ticks)\n";
            }
        }
        else if (event.type == "WEATHER")
        {
            Flight* flight = registry.findFlight(event.target);

            if (flight != nullptr && flight->status != "CRASHED")
            {
                flight->priorityLevel = 7;
                flight->status = "WEATHER_DIVERT";
                flight->emergencyStartTick = currentTick;
                flight->rerouted = false;

                cout << "*** PAN-PAN *** Weather diversion required for "
                     << flight->callsign << " (Window: 4 ticks)\n";
            }
        }
        else if (event.type == "MECHANICAL")
        {
            Flight* flight = registry.findFlight(event.target);

            if (flight != nullptr && flight->status != "CRASHED")
            {
                flight->priorityLevel = 8;
                flight->status = "MECHANICAL";
                flight->emergencyStartTick = currentTick;

                cout << "*** PAN-PAN *** Mechanical failure on "
                     << flight->callsign << " (Window: 5 ticks)\n";
            }
        }
        else if (event.type == "MISSING")
        {
            addMissingFlightRecord(event.target, currentTick);
        }
        else if (event.type == "WAR")
        {
            Flight* flight = registry.findFlight(event.target);

            if (flight != nullptr && flight->status != "CRASHED")
            {
                flight->priorityLevel = 1;
                flight->status = "WAR_ALERT";
                flight->emergencyStartTick = currentTick;

                cout << "*** CHECK SIX - WAR EVENT *** Hostile military aircraft "
                     << flight->callsign << " (Resolve via [07] or [09] within 2 ticks!)\n";
            }
            else
            {
                cout << "War event target is not an active flight: "
                     << event.target << '\n';
            }
        }
    }

    landing.refreshEmergencyPriorities();
}

// --------------------------------------------------
// LANDING / FLIGHT MOVEMENT / ESCALATIONS
// --------------------------------------------------

void GameEngine::landFlightSafely(Flight* flight)
{
    if (flight == nullptr)
        return;

    string callsign = flight->callsign;
    string runway = flight->assignedRunway;
    bool isEmergency = (flight->priorityLevel >= 5 && flight->priorityLevel <= 8);

    if (isEmergency && !isEmergencyRunway(runway))
    {
        cout << "[ATC Warning] Emergency landed on non-emergency runway "
             << runway << " (-10 Credibility).\n";
        applyPenalty(10);
    }

    if (flight->priorityLevel != 9)
        emergenciesResolved++;

    landing.removePendingFlight(flight);
    bst.remove(callsign);
    avl.remove(callsign);

    if (registry.removeFlight(callsign))
    {
        flightsLanded++;
        addCredibility(2);

        cout << callsign << " landed safely on " << runway
             << ". Credibility +2 -> " << credibility << '\n';
    }
    else
    {
        cout << "[ATC Error] Could not remove flight from registration.\n";
    }
}

void GameEngine::moveAndCheckFlights()
{
    Flight* current = registry.getFirstFlight();

    while (current != nullptr)
    {
        Flight* nextFlight = current->next;

        if (current->clearedForLanding && current->status != "CRASHED")
        {
            if (current->currentSector == current->assignedRunway)
            {
                landFlightSafely(current);
                current = nextFlight;
                continue;
            }

            string path[100];
            int pathLen = 0;
            int totalTime = 0;

            if (routeFinder.findFastestRoute(
                    current->currentSector,
                    current->assignedRunway,
                    path,
                    pathLen,
                    totalTime,
                    100) && pathLen >= 2)
            {
                string previousSector = current->currentSector;
                current->currentSector = path[1];

                cout << "  " << current->callsign << " traversed "
                     << previousSector << " -> " << current->currentSector << '\n';

                if (current->currentSector == current->assignedRunway)
                {
                    landFlightSafely(current);
                    current = nextFlight;
                    continue;
                }
            }
        }

        if (current->status != "CRASHED" && current->fuelRemaining > 0)
        {
            current->fuelRemaining--;
        }

        if (current->fuelRemaining == 0 && current->status != "CRASHED")
        {
            current->status = "CRASHED";
            crashes++;

            cout << "\nCRASH: " << current->callsign << '\n';
            history.logCommand("CRASH", current->callsign);
            applyPenalty(50);

            landing.removePendingFlight(current);
            bst.remove(current->callsign);
            avl.remove(current->callsign);

            triggerLoss("Crash of flight " + current->callsign);
        }

        current = nextFlight;
    }
}

void GameEngine::checkEscalations()
{
    if (gameOver)
        return;

    // Cyber alert escalation (2 ticks -> disable corridor, 3 ticks -> tower disabled)
    if (activeCyber.active)
    {
        int elapsed = currentTick - activeCyber.startTick;

        if (elapsed >= 2 && !activeCyber.corridorDisabled)
        {
            if (graph.removeAnyCorridorFromSector(
                    activeCyber.sector,
                    activeCyber.disabledFrom,
                    activeCyber.disabledWeight))
            {
                activeCyber.corridorDisabled = true;
                activeCyber.disabledTo = activeCyber.sector;
                cout << "[CYBER ESCALATION] Corridor " << activeCyber.sector
                     << " <-> " << activeCyber.disabledFrom << " disabled!\n";
            }
        }

        if (elapsed >= 3 && !activeCyber.towerDegraded)
        {
            activeCyber.towerDegraded = true;
            breaches++;
            cout << "[CYBER BREACH] Control Tower disabled by cyber intrusion!\n";
            triggerLoss("Cyber breach disabled the Control Tower.");
            return;
        }
    }

    // Missing flight tick window escalation
    MissingFlightNode* m = missingHead;
    while (m != nullptr)
    {
        if (currentTick - m->spawnTick >= m->tickWindow)
        {
            hijacks++;
            cout << "\n[ALARM] Missing flight " << m->callsign
                 << " breached the Restricted Zone!\n";
            triggerLoss("Missing flight " + m->callsign + " breached Restricted Zone.");
            return;
        }
        m = m->next;
    }

    // Priority-based flight escalations
    Flight* current = registry.getFirstFlight();
    while (current != nullptr)
    {
        Flight* nextFlight = current->next;

        if (current->emergencyStartTick >= 0 && current->status != "CRASHED")
        {
            int elapsed = currentTick - current->emergencyStartTick;

            if (current->priorityLevel == 1 && elapsed >= 2)
            {
                triggerLoss("War aircraft " + current->callsign + " was not countered in 2 ticks.");
                return;
            }
            if (current->priorityLevel == 2 && elapsed >= 3)
            {
                hijacks++;
                triggerLoss("Hijack on " + current->callsign + " was not intercepted in 3 ticks.");
                return;
            }
            if (current->priorityLevel == 5 && elapsed >= 5)
            {
                crashes++;
                applyPenalty(50);
                triggerLoss("Fuel emergency " + current->callsign + " crashed after 5 ticks.");
                return;
            }
            if (current->priorityLevel == 6 && elapsed >= 4)
            {
                cout << "[CASUALTY] Medical emergency on " << current->callsign << " escalated!\n";
                applyPenalty(20);
                current->emergencyStartTick = currentTick;
            }
            if (current->priorityLevel == 7 && !current->rerouted && elapsed >= 4)
            {
                crashes++;
                applyPenalty(50);
                triggerLoss("Weather flight " + current->callsign + " forced crash after 4 ticks.");
                return;
            }
            if (current->priorityLevel == 8 && elapsed >= 5)
            {
                crashes++;
                applyPenalty(50);
                triggerLoss("Mechanical failure on " + current->callsign + " caused crash.");
                return;
            }
        }

        current = nextFlight;
    }
}

// --------------------------------------------------
// GAME MENU ACTIONS [01]-[24]
// --------------------------------------------------

void GameEngine::registerAircraft()
{
    string callsign = promptLine("Enter callsign: ");
    if (callsign.empty() || registry.findFlight(callsign) != nullptr)
    {
        cout << "[ATC Error] Invalid or duplicate callsign (-5 Credibility).\n";
        applyPenalty(5);
        return;
    }

    Flight* flight = new Flight();
    flight->callsign = callsign;
    flight->aircraftType = promptLine("Enter aircraft type: ");
    flight->airline = promptLine("Enter airline: ");
    flight->origin = promptLine("Enter origin: ");
    flight->destination = promptLine("Enter destination: ");

    cout << "Enter passenger count: ";
    if (!(cin >> flight->passengerCount) || flight->passengerCount < 0)
    {
        cin.clear();
        cin.ignore(10000, '\n');
        delete flight;
        cout << "[ATC Error] Invalid passenger count (-5 Credibility).\n";
        applyPenalty(5);
        return;
    }

    cout << "Enter fuel remaining (ticks): ";
    if (!(cin >> flight->fuelRemaining) || flight->fuelRemaining <= 0)
    {
        cin.clear();
        cin.ignore(10000, '\n');
        delete flight;
        cout << "[ATC Error] Invalid fuel (-5 Credibility).\n";
        applyPenalty(5);
        return;
    }

    flight->currentSector = promptLine("Enter current sector: ");
    flight->assignedRunway = promptLine("Enter assigned runway: ");

    cout << "Enter priority (1-9, 9=Normal): ";
    if (!(cin >> flight->priorityLevel) || flight->priorityLevel < 1 || flight->priorityLevel > 9)
    {
        cin.clear();
        cin.ignore(10000, '\n');
        delete flight;
        cout << "[ATC Error] Invalid priority (-5 Credibility).\n";
        applyPenalty(5);
        return;
    }

    flight->arrivalTick = currentTick;
    flight->status = "ACTIVE";
    if (flight->priorityLevel != 9)
        flight->emergencyStartTick = currentTick;

    registry.addFlight(flight);
    bst.insert(flight);
    avl.insert(flight);

    if (flight->priorityLevel == 9)
        landing.enqueueNormal(flight);
    else
        landing.insertEmergency(flight);

    history.logCommand("Register Aircraft", callsign);
    cout << "Aircraft " << callsign << " registered.\n";
}

void GameEngine::registerCrew()
{
    Crew crew;
    crew.employeeID = promptLine("Enter Employee ID: ");
    crew.name = promptLine("Enter Crew Name: ");
    crew.role = promptLine("Enter Role (Pilot / Co-Pilot / Cabin Crew): ");
    crew.assignedCallsign = promptLine("Enter Assigned Callsign: ");

    if (crew.employeeID.empty() || crew.name.empty())
    {
        cout << "[ATC Error] Invalid crew record (-5 Credibility).\n";
        applyPenalty(5);
        return;
    }

    registry.addCrew(crew);
    history.logCommand("Register Crew", crew.assignedCallsign);
    cout << "Crew member " << crew.name << " registered.\n";
}

void GameEngine::searchFlight()
{
    string callsign = promptLine("Enter callsign: ");
    Flight* flight = registry.findFlight(callsign);

    if (flight == nullptr)
    {
        cout << "[ATC Error] Flight not found (-5 Credibility).\n";
        applyPenalty(5);
        return;
    }

    cout << "\nFlight found.\n";
    cout << "Callsign: " << flight->callsign << '\n';
    cout << "Aircraft: " << flight->aircraftType << '\n';
    cout << "Sector: " << flight->currentSector << '\n';
    cout << "Runway: " << flight->assignedRunway << '\n';
    cout << "Fuel: " << flight->fuelRemaining << '\n';
    cout << "Priority: " << flight->priorityLevel << '\n';
    cout << "Status: " << flight->status << '\n';
}

void GameEngine::addNormalArrival()
{
    string callsign = promptLine("Enter normal arrival callsign: ");
    if (callsign.empty() || registry.findFlight(callsign) != nullptr)
    {
        cout << "[ATC Error] Invalid or duplicate callsign (-5 Credibility).\n";
        applyPenalty(5);
        return;
    }

    Flight* flight = new Flight();
    flight->callsign = callsign;
    flight->aircraftType = "ATR 72";
    flight->airline = "BlackBox";
    flight->origin = "Metro";
    flight->destination = "BitLand";
    flight->passengerCount = 70;
    flight->fuelRemaining = 14;
    flight->currentSector = "Air Segment (North)";
    flight->assignedRunway = "Runway 04 (East)";
    flight->priorityLevel = 9;
    flight->arrivalTick = currentTick;
    flight->status = "ACTIVE";

    registry.addFlight(flight);
    bst.insert(flight);
    avl.insert(flight);
    landing.enqueueNormal(flight);
    history.logCommand("Add Normal Arrival", callsign);
    cout << "Normal arrival " << callsign << " added.\n";
}

void GameEngine::addEmergencyArrival()
{
    string callsign = promptLine("Enter emergency arrival callsign: ");
    if (callsign.empty() || registry.findFlight(callsign) != nullptr)
    {
        cout << "[ATC Error] Invalid or duplicate callsign (-5 Credibility).\n";
        applyPenalty(5);
        return;
    }

    int priority = 5;
    cout << "Enter emergency priority (1-8): ";
    if (!(cin >> priority) || priority < 1 || priority > 8)
    {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "[ATC Error] Invalid priority (-5 Credibility).\n";
        applyPenalty(5);
        return;
    }

    Flight* flight = new Flight();
    flight->callsign = callsign;
    flight->aircraftType = "MedEvac-1";
    flight->airline = "BlackBox";
    flight->origin = "Outpost";
    flight->destination = "BitLand";
    flight->passengerCount = 6;
    flight->fuelRemaining = 8;
    flight->currentSector = "Control Tower";
    flight->assignedRunway = "Runway 12 (West)";
    flight->priorityLevel = priority;
    flight->arrivalTick = currentTick;
    flight->emergencyStartTick = currentTick;
    flight->status = DisplayUI::priorityLabel(priority);

    registry.addFlight(flight);
    bst.insert(flight);
    avl.insert(flight);
    landing.insertEmergency(flight);
    history.logCommand("Add Emergency Arrival", callsign);
    cout << "Emergency arrival " << callsign << " added.\n";
}


void GameEngine::processLanding()
{
    Flight* flight = landing.processNextLanding();

    if (flight == nullptr)
    {
        cout << "No pending arrivals.\n";
        return;
    }

    if (flight->status == "CRASHED")
    {
        cout << "[ATC Error] This flight has already crashed.\n";
        return;
    }

    flight->clearedForLanding = true;

    history.logCommand("Process Next Landing", flight->callsign);

    cout << "\nFlight dispatched: " << flight->callsign << '\n';
    cout << "Assigned runway: " << flight->assignedRunway << '\n';
    cout << "Flight cleared for landing.\n";
    cout << "The aircraft will move along its route during the next tick.\n";
}


void GameEngine::clearFlightForRunway()
{
    string callsign = promptLine("Callsign: ");
    Flight* flight = registry.findFlight(callsign);

    if (flight == nullptr || flight->status == "CRASHED")
    {
        cout << "[ATC Error] Non-existent flight (-5 Credibility).\n";
        applyPenalty(5);
        return;
    }

    string runway = promptLine("Runway: ");
    if (!graph.hasSector(runway))
    {
        cout << "[ATC Error] Non-existent runway (-5 Credibility).\n";
        applyPenalty(5);
        return;
    }

    string path[100];
    int pathLen = 0;
    int totalTime = 0;

    if (!routeFinder.findFastestRoute(
            flight->currentSector, runway, path, pathLen, totalTime, 100))
    {
        cout << "[ATC Error] Flight cannot reach " << runway << " (-5 Credibility).\n";
        applyPenalty(5);
        return;
    }

    FlightState priorState = history.captureState(flight);
    history.logCommand("Clear Flight for Runway", callsign);
    history.pushSnapshot(flight, priorState);

    flight->assignedRunway = runway;
    flight->clearedForLanding = true;
    landing.removePendingFlight(flight);
   if (flight->priorityLevel == 1)
{
    flight->priorityLevel = 9;
    flight->status = "ACTIVE";
    flight->emergencyStartTick = -1;
    landing.refreshEmergencyPriorities();
    addCredibility(30);
    emergenciesResolved++;

    cout << "CRO: \"Hostile " << callsign << " cleared. Returning to normal flow.\"\n";
    cout << "Credibility +30 -> " << credibility << '\n';
}
else if (flight->priorityLevel == 5)
{
    flight->priorityLevel = 9;
    flight->status = "ACTIVE";
    flight->emergencyStartTick = -1;
    landing.refreshEmergencyPriorities();
    emergenciesResolved++;

    cout << "CRO: \"" << callsign << ", fuel emergency acknowledged. Cleared for landing " << runway << ".\"\n";
}
else
{
    cout << "CRO: \"" << callsign << ", cleared for landing " << runway << ".\"\n";
    cout << callsign << ": \"Wilco, cleared " << runway << ", " << callsign << ".\"\n";
}
}

void GameEngine::rerouteFlight()
{
    string callsign = promptLine("Callsign: ");
    Flight* flight = registry.findFlight(callsign);

    if (flight == nullptr || flight->status == "CRASHED")
    {
        cout << "[ATC Error] Non-existent flight (-5 Credibility).\n";
        applyPenalty(5);
        return;
    }

    string runway = promptLine("Alternate runway: ");
    if (!graph.hasSector(runway))
    {
        cout << "[ATC Error] Non-existent runway (-5 Credibility).\n";
        applyPenalty(5);
        return;
    }

    string path[100];
    int pathLen = 0;
    int totalTime = 0;

    if (!routeFinder.findFastestRoute(
            flight->currentSector, runway, path, pathLen, totalTime, 100))
    {
        cout << "[ATC Error] Flight cannot reach " << runway << " (-5 Credibility).\n";
        applyPenalty(5);
        return;
    }

    FlightState priorState = history.captureState(flight);
    history.logCommand("Reroute Flight", callsign);
    history.pushSnapshot(flight, priorState);

    flight->assignedRunway = runway;
    flight->rerouted = true;
    flight->clearedForLanding = true;
    landing.removePendingFlight(flight);

    if (flight->priorityLevel == 7)
    {
        flight->priorityLevel = 9;
        flight->status = "ACTIVE";
        flight->emergencyStartTick = -1;
        landing.refreshEmergencyPriorities();
        emergenciesResolved++;
    }

    cout << "CRO: \"Vector " << callsign << " to " << runway << ".\"\n";
    cout << callsign << ": \"Wilco, rerouting to " << runway << ".\"\n";
}

void GameEngine::handleHijackOrWar()
{
    string callsign = promptLine("Enter aircraft callsign: ");
    Flight* flight = registry.findFlight(callsign);

    if (flight == nullptr)
    {
        cout << "[ATC Error] Flight not found (-20 Credibility).\n";
        applyPenalty(20);
        return;
    }

    if (flight->status == "HIJACKED" || flight->priorityLevel == 2)
    {
        FlightState priorState = history.captureState(flight);
        history.logCommand("Intercept Hijack", callsign);
        history.pushSnapshot(flight, priorState);

        flight->status = "ACTIVE";
        flight->priorityLevel = 9;
        flight->emergencyStartTick = -1;

        landing.refreshEmergencyPriorities();
        addCredibility(20);
        emergenciesResolved++;

        cout << "Intercept team dispatched. HIJACK countered.\n";
        cout << "Credibility +20 -> " << credibility << '\n';
    }
    else if (flight->status == "WAR_ALERT" || flight->priorityLevel == 1)
    {
        FlightState priorState = history.captureState(flight);
        history.logCommand("Intercept War Aircraft", callsign);
        history.pushSnapshot(flight, priorState);

        flight->status = "ACTIVE";
        flight->priorityLevel = 9;
        flight->emergencyStartTick = -1;

        landing.refreshEmergencyPriorities();
        addCredibility(30);
        emergenciesResolved++;

        cout << "Interceptor engaged! Hostile " << callsign << " countered.\n";
        cout << "Credibility +30 -> " << credibility << '\n';
    }
    else
    {
        cout << "[ATC Error] No active hijack or war threat for " << callsign << " (-20 Credibility).\n";
        applyPenalty(20);
    }
}

void GameEngine::escalatePriority()
{
    string callsign = promptLine("Callsign: ");
    Flight* flight = registry.findFlight(callsign);

    if (flight == nullptr || flight->status == "CRASHED")
    {
        cout << "[ATC Error] Flight not found (-5 Credibility).\n";
        applyPenalty(5);
        return;
    }

    int newPriority = 0;
    cout << "Enter new priority level (1=Highest .. 9=Normal): ";
    if (!(cin >> newPriority) || newPriority < 1 || newPriority > 9)
    {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "[ATC Error] Invalid priority (-5 Credibility).\n";
        applyPenalty(5);
        return;
    }

    FlightState priorState = history.captureState(flight);
    history.logCommand("Escalate Priority", callsign);
    history.pushSnapshot(flight, priorState);

    flight->priorityLevel = newPriority;
    if (newPriority < 9 && flight->emergencyStartTick < 0)
        flight->emergencyStartTick = currentTick;

    landing.refreshEmergencyPriorities();
    cout << "Priority updated for " << callsign << " -> Level " << newPriority << '\n';
}

void GameEngine::handleCyber()
{
    if (!activeCyber.active)
    {
        cout << "[ATC Error] No active cyber alert to counter (-15 Credibility).\n";
        applyPenalty(15);
        return;
    }

    string sector = promptLine("Enter affected sector: ");
    if (sector != activeCyber.sector)
    {
        cout << "[ATC Error] Wrong sector for active cyber attack (-15 Credibility).\n";
        applyPenalty(15);
        return;
    }

    history.logCommand("Counter Cyber Attack", sector);

    if (activeCyber.corridorDisabled)
    {
        graph.addCorridor(
            activeCyber.disabledFrom,
            activeCyber.disabledTo,
            activeCyber.disabledWeight);
    }

    activeCyber = CyberAlert();
    addCredibility(15);
    emergenciesResolved++;

    cout << "CRO: \"Counter-cyber protocol engaged on " << sector << ".\"\n";
    cout << "Alert resolved. Credibility +15 -> " << credibility << '\n';
}

void GameEngine::handleUndoRedo()
{
    cout << "[1] Undo Last Command  [2] Redo  [3] View Command History\nChoose: ";
    int choice = 1;
    if (!(cin >> choice))
    {
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }

    if (choice == 1)
    {
        if (history.undo(registry))
        {
            landing.refreshEmergencyPriorities();
            cout << "Undo successful.\n";
        }
        else
        {
            cout << "Nothing to undo.\n";
        }
    }
    else if (choice == 2)
    {
        if (history.redo(registry))
        {
            landing.refreshEmergencyPriorities();
            cout << "Redo successful.\n";
        }
        else
        {
            cout << "Nothing to redo.\n";
        }
    }
    else if (choice == 3)
    {
        history.displayHistory(10);
    }
}

void GameEngine::searchMissingFlight()
{
    if (missingHead == nullptr)
    {
        cout << "[ATC Error] No active missing flights (-5 Credibility).\n";
        applyPenalty(5);
        return;
    }

    string key = promptLine("Enter missing flight callsign or last known sector: ");
    MissingFlightNode* m = findMissingFlight(key);

    if (m == nullptr)
    {
        cout << "[ATC Error] Missing flight not found (-5 Credibility).\n";
        applyPenalty(5);
        return;
    }

    if (credibility < m->credThreshold)
    {
        cout << "[ATC Error] Insufficient credibility (" << credibility
             << " < " << m->credThreshold << ") (-5 Credibility).\n";
        applyPenalty(5);
        return;
    }

    if (radar.searchMissingFlight(m->lastKnownSector))
    {
        string foundCallsign = m->callsign;
        removeMissingFlight(foundCallsign);
        addCredibility(20);
        emergenciesResolved++;
        history.logCommand("Search Missing Flight", foundCallsign);

        cout << "Flight " << foundCallsign << " located. Credibility +20 -> "
             << credibility << '\n';
    }
}

void GameEngine::findRoute() const
{
    string source = promptLine("Enter source sector: ");
    string destination = promptLine("Enter destination runway/sector: ");

    string path[100];
    int pathLength = 0;
    int totalTime = 0;

    bool found = routeFinder.findFastestRoute(
        source,
        destination,
        path,
        pathLength,
        totalTime,
        100);

    if (!found)
    {
        cout << "[ATC Error] No route found.\n";
        return;
    }

    routeFinder.printRoute(path, pathLength, totalTime);
}

void GameEngine::generateMST()
{
    if (radarMST.computeMST())
    {
        radarMST.displayMST();
        radarMST.verifyConnectivity();
    }
}

// --------------------------------------------------
// ADVANCE SIMULATION TICK
// --------------------------------------------------

void GameEngine::advanceTick()
{
    if (currentTick >= maxTicks)
    {
        gameOver = true;
        won = true;
        return;
    }

    currentTick++;
    actionsRemaining = 2;

    cout << "\n--- TICK " << currentTick << " / " << maxTicks << " ---\n";
    cout << "Simulation advance:\n";

    processScenarioEvents();
    moveAndCheckFlights();
    checkEscalations();

    if (currentTick >= maxTicks && !gameOver)
    {
        gameOver = true;
        won = true;
    }

    displayStatus();
}

// --------------------------------------------------
// FINISH GAME
// --------------------------------------------------

void GameEngine::finishGame()
{
    DisplayUI::displayEndModal(
        won,
        commander,
        credibility,
        currentTick,
        flightsLanded,
        emergenciesResolved,
        crashes,
        hijacks,
        breaches,
        failureCause
    );

    bool saved = persistence.saveResult(
        getDataPath("leaderboard.txt"),
        commander,
        won ? "WIN" : "LOSE",
        credibility,
        currentTick,
        crashes,
        hijacks,
        breaches);

    if (saved)
        cout << "Result saved to leaderboard.txt.\n";
    else
        cout << "[ATC Error] Could not save the game result.\n";
}

// --------------------------------------------------
// PLAY ONE GAME SESSION
// --------------------------------------------------

void GameEngine::playNewGame()
{
    resetSession();

    while (true)
    {
        commander = promptLine("Enter CRO name (no spaces, use '_' or '.'): ");
        bool hasSpace = (commander.find(' ') != string::npos ||
                         commander.find('\t') != string::npos);

        if (!commander.empty() && !hasSpace)
            break;

        cout << "[ATC Error] Name must be non-empty and contain no spaces.\n";
    }

    if (!loadGameData())
    {
        cout << "[ATC Error] Could not load game data.\n";
        return;
    }

    while (!gameOver)
    {
        displayMenu();

        int choice;
        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(10000, '\n');

            cout << "[ATC Error] Invalid input. Enter a menu number (-5 Credibility).\n";
            applyPenalty(5);
            continue;
        }

        bool isFree = (choice == 13 || choice == 14 || choice == 15 ||
                       choice == 16 || choice == 22 || choice == 23);

        int actionCost = 1;
        if ((choice == 8 || choice == 20) && activeCyber.towerDegraded)
            actionCost = 2;

        if (!isFree && choice >= 1 && choice <= 21 && actionsRemaining < actionCost)
        {
            cout << "[ATC Error] Not enough actions remaining this turn.\n";
            continue;
        }

        switch (choice)
        {
        case 1:
            registerAircraft();
            break;
        case 2:
            registerCrew();
            break;
        case 3:
            searchFlight();
            break;
        case 4:
            addNormalArrival();
            break;
        case 5:
            addEmergencyArrival();
            break;
        case 6:
            processLanding();
            break;
        case 7:
            clearFlightForRunway();
            break;
        case 8:
            rerouteFlight();
            break;
        case 9:
            handleHijackOrWar();
            break;
        case 10:
            escalatePriority();
            break;
        case 11:
            handleCyber();
            break;
        case 12:
            handleUndoRedo();
            break;
        case 13:
            landing.displayHeap();
            landing.displayNormalQueue();
            break;
        case 14:
            registry.displayAllCrew();
            break;
        case 15:
            displayFlights();
            bst.inorderTraversal();
            avl.inorderTraversal();
            registry.displayHashStats();
            break;
        case 16:
            graph.displayAdjacencyList();
            graph.displayAdjacencyMatrix();
            break;
        case 17:
            radar.bfsFrom(promptLine("Enter source sector (e.g. Control Tower): "));
            break;
        case 18:
            radar.dfsFrom(promptLine("Enter source sector (e.g. Control Tower): "));
            break;
        case 19:
            searchMissingFlight();
            break;
        case 20:
            findRoute();
            break;
        case 21:
            generateMST();
            break;
        case 22:
            cout << "\nBST height: " << bst.height();
            cout << "\nAVL height: " << avl.height() << '\n';
            break;
        case 23:
            cout << "[End Turn - advancing to next tick]\n";
            advanceTick();
            continue;
        case 24:
            triggerLoss("CRO exited mission early.");
            continue;
        default:
            cout << "[ATC Error] Invalid option (-5 Credibility).\n";
            applyPenalty(5);
            continue;
        }

        if (!isFree && !gameOver)
        {
            actionsRemaining -= actionCost;
            if (actionsRemaining <= 0)
            {
                cout << "\n[Turn complete - advancing to next tick]\n";
                advanceTick();
            }
        }
    }

    finishGame();
}

// --------------------------------------------------
// MAIN MENU LOOP
// --------------------------------------------------

void GameEngine::run()
{
    bool running = true;

    while (running)
    {
        MenuUI::displayMainMenu(getDataPath("mainmenu.txt"));
        cout << "Choice: ";

        int choice;
        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "[ATC Error] Invalid input. Enter 1-5.\n";
            continue;
        }

        switch (choice)
        {
        case 1:
            playNewGame();
            break;
        case 2:
            persistence.displayLeaderboard(getDataPath("leaderboard.txt"));
            break;
        case 3:
            if (!MenuUI::displayTextFile(getDataPath("about.txt")))
                cout << "[ATC Error] Cannot open about.txt.\n";
            break;
        case 4:
            if (!MenuUI::displayTextFile(getDataPath("rules.txt")))
                cout << "[ATC Error] Cannot open rules.txt.\n";
            break;
        case 5:
            running = false;
            break;
        default:
            cout << "[ATC Error] Invalid main menu option.\n";
            break;
        }
    }
}
