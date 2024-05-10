#ifndef MENU_HPP
#define MENU_HPP

#include "TSP.hpp"
#include <chrono>

class Menu
{
public:
    Menu();
    std::string upperCase(const std::string &str);
    void mainMenu();
    void goBackMainMenu();
    void backtrackingToy();
    void triangularApproximationToy();
    void triangularApproximationRealWorld();

private:
    TSP tspNetwork;
};

void printBtMenu(TSP &tsp);

#endif // MENU_HPP
