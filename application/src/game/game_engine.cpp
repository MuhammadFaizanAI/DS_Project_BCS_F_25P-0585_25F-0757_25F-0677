#include "../../include/game/game_engine.hpp"
#include <fstream>
#include <sstream>

#include <iostream>
#include <string>

using namespace std;

GameEngine::GameEngine()
    : radar(graph),
      routeFinder(graph)
{
    currentTick = 0;
    maxTicks = 30;
    credibility = 100;

    crashes = 0;
    hijacks = 0;
    breaches = 0;
    flightsLanded = 0;

    nextScenarioEvent = 0;

    gameOver = false;
    won = false;
}

// --------------------------------------------------
// LOAD ALL REQUIRED DATA
// --------------------------------------------------

bool GameEngine::loadGameData()
{

    cout << "\nLoading MayDay-404 data...\n";

    if (!persistence.loadFlights(
            "data/flights.txt",
            registry))
        return false;

    if (!persistence.loadCrew(
            "data/crew.txt",
            registry))
        return false;

    if (!persistence.loadAirspace(
            "data/airspace.txt",
            graph))
        return false;

    if (!persistence.loadScenario(
            "data/scenario.txt"))
        return false;

    ifstream rulesFile("data/rules.txt");

    if (!rulesFile.is_open())
    {
        cout << "Cannot open rules.txt\n";
        return false;
    }

    string line;

    while (getline(rulesFile, line))
    {

        size_t separator = line.find('=');

        if (separator == string::npos)
            continue;

        string key = line.substr(0, separator);
        string value = line.substr(separator + 1);

        // Remove spaces from the beginning and end.
        while (!key.empty() && key.back() == ' ')
            key.pop_back();

        while (!value.empty() && value[0] == ' ')
            value.erase(0, 1);

        try
        {
            if (key == "Max Ticks")
                maxTicks = stoi(value);

            else if (key == "Starting Credibility")
                credibility = stoi(value);
        }
        catch (...)
        {
            cout << "Invalid rule value: " << line << '\n';
            rulesFile.close();
            return false;
        }
    }

    rulesFile.close();

    // Insert the already registered flights into both trees
    // and place them in the appropriate landing structure.

    Flight *current = registry.getFirstFlight();

    while (current != nullptr)
    {

        bst.insert(current);
        avl.insert(current);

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
// DISPLAY GAME MENU
// --------------------------------------------------

void GameEngine::displayMenu() const
{

    cout << "\n========== MAYDAY-404 ==========\n";
    cout << "Tick: " << currentTick
         << " / " << maxTicks << '\n';

    cout << "\n[1]  Display flights";
    cout << "\n[2]  Search flight";
    cout << "\n[3]  Process next landing";
    cout << "\n[4]  Display normal queue";
    cout << "\n[5]  Display emergency heap";
    cout << "\n[6]  Display BST manifest";
    cout << "\n[7]  Display AVL manifest";
    cout << "\n[8]  Compare BST and AVL heights";
    cout << "\n[9]  Display airspace";
    cout << "\n[10] BFS radar sweep";
    cout << "\n[11] DFS sector traversal";
    cout << "\n[12] Find fastest route";
    cout << "\n[13] Display crew";
    cout << "\n[14] Display hash table statistics";
    cout << "\n[15] Undo";
    cout << "\n[16] Redo";
    cout << "\n[17] Command history";
    cout << "\n[18] Intercept hijack";
    cout << "\n[19] Counter cyber attack";
    cout << "\n[20] Advance tick";
    cout << "\n[0]  End game";

    cout << "\n================================\n";
    cout << "Credibility: " << credibility << '\n';
    cout << "Choose: ";
}

// --------------------------------------------------
// DISPLAY STATUS
// --------------------------------------------------

void GameEngine::displayStatus() const
{

    cout << "\n========== CURRENT STATUS ==========\n";

    cout << "Tick: " << currentTick << '\n';
    cout << "Credibility: " << credibility << '\n';
    cout << "Flights landed: " << flightsLanded << '\n';
    cout << "Crashes: " << crashes << '\n';
    cout << "Hijacks: " << hijacks << '\n';
    cout << "Cyber breaches: " << breaches << '\n';

    cout << "====================================\n";
}

// --------------------------------------------------
// DISPLAY FLIGHTS
// --------------------------------------------------

void GameEngine::displayFlights() const
{

    cout << "\n========== ACTIVE FLIGHTS ==========\n";

    Flight *current = registry.getFirstFlight();

    if (current == nullptr)
    {
        cout << "No active flights.\n";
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
// PROCESS SCENARIO EVENTS
// --------------------------------------------------

void GameEngine::processScenarioEvents()
{

    while (nextScenarioEvent <
           persistence.getScenarioCount())
    {

        ScenarioEvent event =
            persistence.getScenarioEvent(nextScenarioEvent);

        if (event.tick != currentTick)
            break;

        nextScenarioEvent++;

        cout << "\n[SCENARIO EVENT] "
             << event.type << " : "
             << event.target << '\n';

        // Spawn a new flight.
        if (event.type == "SPAWN")
        {

            Flight *flight = new Flight();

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

            if (!registry.addFlight(flight))
            {
                delete flight;
                cout << "Could not register spawned flight.\n";
                continue;
            }

            bst.insert(flight);
            avl.insert(flight);

            if (flight->priorityLevel == 9)
                landing.enqueueNormal(flight);
            else
                landing.insertEmergency(flight);

            cout << "New flight registered: "
                 << flight->callsign << '\n';
        }

        else if (event.type == "HIJACK")
        {
            Flight *flight = registry.findFlight(event.target);

            if (flight != nullptr)
            {
                flight->priorityLevel = 2;
                flight->status = "HIJACKED";
                hijacks++;

                cout << "Hijack alert for "
                     << flight->callsign << '\n';
            }
        }

        else if (event.type == "CYBER")
        {

            cout << "Cyber alert in sector "
                 << event.target << '\n';

            // Disable the Control Tower connection to this sector.
            if (graph.removeCorridor(
                    "Control Tower",
                    event.target))
            {

                cout << "Corridor disabled by cyber incident.\n";
            }
        }

        else if (event.type == "FUEL")
        {
            Flight *flight = registry.findFlight(event.target);

            if (flight != nullptr)
            {
                flight->priorityLevel = 5;

                cout << "Fuel emergency for "
                     << flight->callsign << '\n';
            }
        }

        else if (event.type == "MISSING")
        {

            cout << "Missing aircraft reported.\n";
            cout << "Last known sector: "
                 << event.target << '\n';

            bool found = radar.searchMissingFlight(event.target);

            if (found)
            {
                credibility += 20;
                cout << "Credibility increased by 20.\n";
            }
        }

        else if (event.type == "WAR")
        {
            Flight *flight = registry.findFlight(event.target);

            if (flight != nullptr)
            {
                flight->priorityLevel = 1;
                flight->status = "WAR_ALERT";

                cout << "War alert for "
                     << flight->callsign << '\n';
            }
            else
            {
                cout << "War event target is not an active flight: "
                     << event.target << '\n';
            }
        }
    }

    // Reorganize landing structures after all scenario priority changes.
    landing.refreshEmergencyPriorities();
}

// --------------------------------------------------
// PROCESS NEXT LANDING
// --------------------------------------------------

void GameEngine::processLanding()
{

    Flight *flight = landing.processNextLanding();

    if (flight == nullptr)
    {
        cout << "No pending arrivals.\n";
        return;
    }

    string callsign = flight->callsign;

    cout << "\nProcessing landing for "
         << callsign << '\n';

    cout << "Assigned runway: "
         << flight->assignedRunway << '\n';

    // Remove from all non-owning indexes first.
    bst.remove(callsign);
    avl.remove(callsign);

    // Registration owns and deletes the Flight object.
    if (registry.removeFlight(callsign))
    {

        flightsLanded++;
        credibility += 2;

        cout << callsign << " landed successfully.\n";
        cout << "Credibility increased by 2.\n";
    }
}

// --------------------------------------------------
// SEARCH FLIGHT
// --------------------------------------------------

void GameEngine::searchFlight()
{

    string callsign;

    cout << "Enter callsign: ";
    cin >> callsign;

    Flight *flight = registry.findFlight(callsign);

    if (flight == nullptr)
    {
        cout << "Flight not found.\n";
        return;
    }

    cout << "\nFlight found.\n";
    cout << "Callsign: " << flight->callsign << '\n';
    cout << "Sector: " << flight->currentSector << '\n';
    cout << "Runway: " << flight->assignedRunway << '\n';
    cout << "Fuel: " << flight->fuelRemaining << '\n';
    cout << "Priority: " << flight->priorityLevel << '\n';
}

// --------------------------------------------------
// FASTEST ROUTE
// --------------------------------------------------

void GameEngine::findRoute()
{

    string source;
    string destination;

    cout << "Enter source sector: ";
    cin.ignore();
    getline(cin, source);

    cout << "Enter destination sector: ";
    getline(cin, destination);

    string path[100];

    int pathLength = 0;
    int totalTime = 0;

    bool found = routeFinder.findFastestRoute(
        source,
        destination,
        path,
        pathLength,
        totalTime);

    if (!found)
    {
        cout << "No route found.\n";
        return;
    }

    cout << "\nFastest route:\n";

    for (int i = 0; i < pathLength; i++)
    {
        cout << path[i];

        if (i < pathLength - 1)
            cout << " -> ";
    }

    cout << "\nTotal travel time: "
         << totalTime << '\n';
}

// --------------------------------------------------
// HANDLE HIJACK
// --------------------------------------------------

void GameEngine::handleHijack()
{

    string callsign;

    cout << "Enter hijacked flight callsign: ";
    cin >> callsign;

    Flight *flight = registry.findFlight(callsign);

    if (flight == nullptr ||
        flight->status != "HIJACKED")
    {

        cout << "No active hijack for this flight.\n";
        return;
    }

    flight->status = "ACTIVE";
    flight->priorityLevel = 9;

    landing.refreshEmergencyPriorities();

    credibility += 20;

    cout << "Hijack intercepted successfully.\n";
    cout << "Credibility +20.\n";
}

// --------------------------------------------------
// HANDLE CYBER INCIDENT
// --------------------------------------------------

void GameEngine::handleCyber()
{

    string from;
    string to;

    cout << "Enter corridor starting sector: ";
    cin.ignore();
    getline(cin, from);

    cout << "Enter corridor ending sector: ";
    getline(cin, to);

    // This option restores a corridor if it was disabled.
    // If the corridor already exists, addCorridor updates
    // its weight.

    int weight;

    cout << "Enter corridor travel weight: ";
    cin >> weight;

    if (graph.addCorridor(from, to, weight))
    {
        credibility += 15;

        cout << "Cyber incident countered.\n";
        cout << "Corridor restored.\n";
        cout << "Credibility +15.\n";
    }
    else
    {
        cout << "Could not restore corridor.\n";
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

    cout << "\nAdvancing to tick "
         << currentTick << "...\n";

    // Apply scheduled scenario events first.
    processScenarioEvents();

    // Update fuel for every active flight.
    Flight *current = registry.getFirstFlight();

    while (current != nullptr)
    {

        if (current->fuelRemaining > 0)
            current->fuelRemaining--;

        if (current->fuelRemaining == 0 &&
            current->status != "CRASHED")
        {

            current->status = "CRASHED";

            crashes++;
            credibility -= 50;

            cout << "\nCRASH: "
                 << current->callsign << '\n';

            cout << "Credibility -50.\n";
        }

        current = current->next;
    }

    if (credibility <= 0)
    {
        credibility = 0;
        gameOver = true;
        won = false;
    }

    if (crashes > 0)
    {
        gameOver = true;
        won = false;
    }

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

    cout << "\n========== GAME OVER ==========\n";

    if (won)
        cout << "RESULT: WIN\n";
    else
        cout << "RESULT: LOSE\n";

    displayStatus();

    persistence.saveResult(
        "data/leaderboard.txt",
        commander,
        won ? "WIN" : "LOSE",
        credibility,
        currentTick,
        crashes,
        hijacks,
        breaches);

    cout << "Result saved to leaderboard.txt.\n";
}

// --------------------------------------------------
// MAIN GAME LOOP
// --------------------------------------------------

void GameEngine::run()
{

    cout << "\n================================\n";
    cout << "          MAYDAY-404\n";
    cout << "     AIR TRAFFIC CONTROL\n";
    cout << "================================\n";

    cout << "Enter CRO name: ";
    getline(cin, commander);

    if (commander.empty())
        commander = "Unknown";

    if (!loadGameData())
    {
        cout << "Could not load game data.\n";
        return;
    }

    while (!gameOver)
    {

        displayMenu();

        int choice;
        cin >> choice;

        switch (choice)
        {

        case 1:
            displayFlights();
            break;

        case 2:
            searchFlight();
            break;

        case 3:
            processLanding();
            break;

        case 4:
            landing.displayNormalQueue();
            break;

        case 5:
            landing.displayHeap();
            break;

        case 6:
            bst.inorderTraversal();
            break;

        case 7:
            avl.inorderTraversal();
            break;

        case 8:
            cout << "\nBST height: "
                 << bst.height();

            cout << "\nAVL height: "
                 << avl.height() << '\n';
            break;

        case 9:
            graph.displayAdjacencyList();
            graph.displayAdjacencyMatrix();
            break;

        case 10:
            radar.bfsFrom("Control Tower");
            break;

        case 11:
            radar.dfsFrom("Control Tower");
            break;

        case 12:
            findRoute();
            break;

        case 13:
            registry.displayAllCrew();
            break;

        case 14:
            registry.displayHashStats();
            break;

        case 15:
            if (history.undo(registry))
                cout << "Undo successful.\n";
            else
                cout << "Nothing to undo.\n";
            break;

        case 16:
            if (history.redo(registry))
                cout << "Redo successful.\n";
            else
                cout << "Nothing to redo.\n";
            break;

        case 17:
            history.displayHistory(10);
            break;

        case 18:
            handleHijack();
            break;

        case 19:
            handleCyber();
            break;

        case 20:
            advanceTick();
            break;

        case 0:
            gameOver = true;
            won = false;
            break;

        default:
            cout << "Invalid option.\n";
            credibility -= 5;

            if (credibility <= 0)
            {
                credibility = 0;
                gameOver = true;
                won = false;
            }
        }
    }

    finishGame();
}