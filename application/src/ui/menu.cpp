#include "../../include/ui/menu.hpp"

#include <fstream>
#include <iostream>

using namespace std;

bool MenuUI::displayTextFile(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    string line;
    cout << '\n';
    while (getline(file, line)) {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        cout << line << '\n';
    }
    file.close();
    return true;
}

void MenuUI::displayMainMenu(const string& filename) {
    if (!displayTextFile(filename)) {
        cout << "\n======= MayDay-404 =======\n";
        cout << "======= MAIN MENU =======\n";
        cout << "[1] New Game\n";
        cout << "[2] View Leader Board\n";
        cout << "[3] About\n";
        cout << "[4] Rules\n";
        cout << "[5] Exit\n";
        cout << "==========================\n";
    }
}

void MenuUI::displayGameMenu(const string& filename) {
    if (!displayTextFile(filename)) {
        cout << "\n======================= MayDay-404 ===============================\n";
        cout << "[01] Register Aircraft          [13] Display Pending Arrivals\n";
        cout << "[02] Register Crew Member       [14] Display Crew Members\n";
        cout << "[03] Search Flight by Call Sign [15] Display Flight Records\n";
        cout << "[04] Add Normal Arrival         [16] Display Airspace Network\n";
        cout << "[05] Add Emergency Arrival      [17] BFS Radar Sweep\n";
        cout << "[06] Process Next Landing       [18] DFS Sector Traversal\n";
        cout << "[07] Clear Flight for Runway    [19] Search for Missing Flight\n";
        cout << "[08] Reroute Flight             [20] Find Fastest Route to Runway\n";
        cout << "[09] Intercept Aircraft         [21] Generate Minimum Radar Coverage\n";
        cout << "[10] Escalate Priority          [22] Compare BST and AVL Heights\n";
        cout << "[11] Counter Cyber Attack       [23] End Turn/Advance Tick\n";
        cout << "[12] Undo Last Command          [24] Exit to Main Menu\n";
        cout << "=================================================================\n";
    }
}
