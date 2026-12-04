#pragma once

#include <string>

class MenuUI {
public:
    static bool displayTextFile(const std::string& filename);
    static void displayMainMenu(const std::string& filename);
    static void displayGameMenu(const std::string& filename);
};
