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

    bool runnedBacktrackingFlag = false;
    std::chrono::microseconds btShippingPlot, btStadiumsPlot, btTourismPlot = std::chrono::microseconds(INT_MAX);
    std::chrono::microseconds approxShippingPlot, approxStadiumsPlot, approxTourismPlot = std::chrono::microseconds(INT_MAX);
};

std::chrono::microseconds printBtMenu(TSP &tsp);
std::chrono::microseconds printApproxMenu(TSP &tsp);

#endif // MENU_HPP
