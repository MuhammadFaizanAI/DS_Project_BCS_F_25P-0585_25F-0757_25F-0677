#pragma once

#include "../modules/registration.hpp"
#include "../modules/emergency_landing.hpp"
#include "../modules/command_history.hpp"
#include "../modules/flight_manifest.hpp"
#include "../modules/flight_index.hpp"
#include "../modules/leaderboard.hpp"

#include "../data_structures/space_graph.hpp"

#include "../modules/radar_sweep.hpp"
#include "../modules/route_finder.hpp"
#include "../modules/radar_mst.hpp"

#include <string>

struct MissingFlightNode {
    std::string callsign;
    std::string lastKnownSector;
    int tickWindow;
    int credThreshold;
    int spawnTick;
    MissingFlightNode* next;

    MissingFlightNode()
        : tickWindow(9), credThreshold(40), spawnTick(0), next(nullptr) {}
};

struct CyberAlert {
    bool active;
    std::string sector;
    int startTick;
    bool corridorDisabled;
    std::string disabledFrom;
    std::string disabledTo;
    int disabledWeight;
    bool towerDegraded;

    CyberAlert()
        : active(false),
          startTick(0),
          corridorDisabled(false),
          disabledWeight(0),
          towerDegraded(false) {}
};

class GameEngine {
private:
    Registration registry;
    EmergencyLanding landing;
    CommandHistory history;

    FlightManifest bst;
    FlightIndex avl;

    SpaceGraph graph;
    RadarSweep radar;
    RouteFinder routeFinder;
    RadarMST radarMST;

    LeaderBoard persistence;

    MissingFlightNode* missingHead;
    CyberAlert activeCyber;

    int currentTick;
    int maxTicks;
    int credibility;
    int actionsRemaining;

    int crashes;
    int hijacks;
    int breaches;
    int flightsLanded;
    int emergenciesResolved;

    int nextScenarioEvent;

    bool gameOver;
    bool won;

    std::string failureCause;
    std::string commander;

    void resetSession();
    void clearMissingFlights();
    bool loadGameData();
    void loadRules();

    void addCredibility(int delta);
    void applyPenalty(int basePenalty);

    static bool isEmergencyRunway(const std::string& runway);
    static void trimString(std::string& s);
    static std::string promptLine(const std::string& label);

    void addMissingFlightRecord(const std::string& target, int tick);
    MissingFlightNode* findMissingFlight(const std::string& key) const;
    bool removeMissingFlight(const std::string& key);

    void displayMenu() const;
    void displayStatus() const;
    void displayFlights() const;

    void processScenarioEvents();
    void moveAndCheckFlights();
    void checkEscalations();
    void advanceTick();

    void registerAircraft();
    void registerCrew();
    void searchFlight();
    void addNormalArrival();
    void addEmergencyArrival();
    void processLanding();
    void clearFlightForRunway();
    void rerouteFlight();
    void handleHijackOrWar();
    void escalatePriority();
    void handleCyber();
    void handleUndoRedo();
    void searchMissingFlight();
    void findRoute() const;
    void generateMST();

    void landFlightSafely(Flight* flight);
    void triggerLoss(const std::string& cause);
    void playNewGame();
    void finishGame();

public:
    GameEngine();
    ~GameEngine();

    GameEngine(const GameEngine&) = delete;
    GameEngine& operator=(const GameEngine&) = delete;

    void run();
};
