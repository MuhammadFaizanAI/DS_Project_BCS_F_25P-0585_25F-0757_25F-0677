#pragma once

#include "../modules/registration.hpp"
#include "../modules/emergency_landing.hpp"
#include "../modules/command_history.hpp"
#include "../modules/leaderboard.hpp"

#include "../data_structures/bst_flight.hpp"
#include "../data_structures/avl_flight.hpp"
#include "../data_structures/space_graph.hpp"

#include "../modules/radar_sweep.hpp"
#include "../modules/route_finder.hpp"

#include <string>

class GameEngine {
private:
    Registration registry;
    EmergencyLanding landing;
    CommandHistory history;

    BSTflight bst;
    AVLflight avl;

    SpaceGraph graph;
    RadarSweep radar;
    RouteFinder routeFinder;

    LeaderBoard persistence;

    int currentTick;
    int maxTicks;
    int credibility;

    int crashes;
    int hijacks;
    int breaches;
    int flightsLanded;

    int nextScenarioEvent;

    bool gameOver;
    bool won;

    std::string commander;

    bool loadGameData();

    void displayMenu() const;
    void displayStatus() const;
    void displayFlights() const;

    void processScenarioEvents();
    void advanceTick();

    void processLanding();
    void searchFlight();
    void findRoute();

    void handleHijack();
    void handleCyber();

    void finishGame();

public:
    GameEngine();

    void run();
};