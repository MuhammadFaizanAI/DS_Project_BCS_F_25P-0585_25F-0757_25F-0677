#pragma once

#include "../modules/registration.hpp"
#include "../data_structures/space_graph.hpp"

#include <string>

struct ScenarioEvent {
    int tick;
    std::string type;
    std::string target;

    // Used only when type == SPAWN.
    std::string aircraftType;
    std::string airline;
    std::string origin;
    std::string destination;
    int passengers;
    int fuel;
    std::string sector;
    std::string runway;
    int priority;
    int arrivalTick;

    ScenarioEvent()
        : tick(0),
          passengers(0),
          fuel(0),
          priority(9),
          arrivalTick(0) {}
};

struct LeaderboardEntry {
    int rankId;
    std::string commander;
    std::string result;
    int credibility;
    int ticks;
    int crashes;
    int hijacks;
    int breaches;
    std::string date;

    LeaderboardEntry()
        : rankId(0),
          credibility(0),
          ticks(0),
          crashes(0),
          hijacks(0),
          breaches(0) {}
};

class LeaderBoard {
private:
    ScenarioEvent events[100];
    int eventCount;

    static void trimCR(std::string& s);
    static int dateSortKey(const std::string& ddmmyy);
    static bool isHigherRanked(const LeaderboardEntry& a, const LeaderboardEntry& b);
    void sortEntries(LeaderboardEntry* entries, int count) const;

public:
    LeaderBoard();

    bool loadFlights(
        const std::string& filename,
        Registration& registry
    );

    bool loadCrew(
        const std::string& filename,
        Registration& registry
    );

    bool loadAirspace(
        const std::string& filename,
        SpaceGraph& graph
    );

    bool loadScenario(const std::string& filename);

    int getScenarioCount() const;

    ScenarioEvent getScenarioEvent(int index) const;

    bool saveResult(
        const std::string& filename,
        const std::string& commander,
        const std::string& result,
        int credibility,
        int ticks,
        int crashes,
        int hijacks,
        int breaches
    );

    void displayLeaderboard(const std::string& filename) const;
};


