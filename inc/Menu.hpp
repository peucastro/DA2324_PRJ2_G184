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
    void greedyToy();
    void greedyRealWorld();
    void incompleteToy(unsigned int src);
    void incompleteRealWorld(unsigned int src);

private:
    TSP tspNetwork;

    bool runnedBacktrackingToyFlag = false;
    bool runnedApproxToyFlag, runnedApproxRealWorldFlag = false;

    std::pair<double, std::chrono::microseconds> btShipping, btStadiums, btTourism;
    std::pair<double, std::chrono::microseconds> approxStadiums, approxTourism;
    std::pair<double, std::chrono::microseconds> approxReal1, approxReal2, approxReal3;
    std::pair<double, std::chrono::microseconds> greedyStadiums, greedyTourism;
    std::pair<double, std::chrono::microseconds> greedyReal1, greedyReal2, greedyReal3;
    std::pair<double, std::chrono::microseconds> incompleteStadiums, incompleteTourism, incompleteShipping;
    std::pair<double, std::chrono::microseconds> incompleteReal1, incompleteReal2, incompleteReal3;
};

std::pair<double, std::chrono::microseconds> printBtMenu(TSP &tsp);
std::pair<double, std::chrono::microseconds> printApproxMenu(TSP &tsp, bool showPath);
std::pair<double, std::chrono::microseconds> printGreedyMenu(TSP &tsp, bool showPath);
std::pair<double, std::chrono::microseconds> printIncompleteMenu(TSP &tsp, Vertex<Node>* src, bool showPath);

#endif // MENU_HPP
