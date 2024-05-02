#ifndef PROJ2_MENU_HPP
#define PROJ2_MENU_HPP

#include "TSP.hpp"

class Menu
{
public:
    Menu();
    std::string upperCase(const std::string &str);
    void mainMenu();
    void backtrackingToy();
    void triangularApproximationToy();
    void triangularApproximationRealWorld();

private:
    TSP tspNetwork;
};

#endif // PROJ2_MENU_HPP
