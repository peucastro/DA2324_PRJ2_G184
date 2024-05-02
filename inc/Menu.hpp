#ifndef PROJ2_MENU_HPP
#define PROJ2_MENU_HPP

#include "TSP.hpp"

class Menu
{
public:
    Menu(TSP &tspNetwork);
    std::string upperCase(const std::string &str);
    void mainMenu();
    void callBacktracking();

private:
    TSP tspNetwork;
};

#endif //PROJ2_MENU_HPP
