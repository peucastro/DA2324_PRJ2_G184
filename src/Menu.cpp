#include "../inc/Menu.hpp"
using namespace std;

void clearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

Menu::Menu()
{
    clearScreen();
    mainMenu();
}

std::string Menu::upperCase(const std::string &str)
{
    string s;
    for (char c : str)
    {
        s += toupper(c);
    }
    return s;
}

void Menu::mainMenu()
{
    unsigned int option;
    cout << "=================================================================================================" << endl
         << "Welcome dear user, it is nice to have you here!" << endl
         << "Let's explore the Travel Salesman Problem together" << endl
         << "Please enter your option:" << endl
         << endl
         << "[1] Check the backtracking algorithmic approach to the TSP for the small graphs." << endl
         << "[2] Do not click." << endl
         << "[0] Exit" << endl
         << "=================================================================================================" << endl
         << "-> ";
    cin >> option;
    clearScreen();

    switch (option)
    {
    case 1:
    {
        clearScreen();
        backtrackingToy();
        break;
    }
    case 2:
    {
        clearScreen();
        break;
    }
    case 0:
    {
        exit(EXIT_SUCCESS);
    }
    default:
    {
        clearScreen();
        cout << "Invalid option! Please try again:" << endl
             << endl;
        mainMenu();
    }
    }
}

void Menu::goBackMainMenu()
{
    unsigned int option;
    cout << "[0] Go back to the main menu." << endl
         << endl;

    while (true)
    {
        cout << "-> ", cin >> option;
        if (option == 0)
        {
            clearScreen();
            mainMenu();
            break;
        }
        else
        {
            cout << "Invalid option, please try again:" << endl
                 << endl;
        }
    }
}

void printBtMenu(TSP &tsp)
{
    vector<vector<double>> dists = createAdjacencyMatrix(tsp.getNetworkGraph());
    vector<unsigned int> path(tsp.getNetworkGraph()->getNumVertex());
    auto t1 = chrono::high_resolution_clock::now();
    double cost = tsp.backtracking(dists, tsp.getNetworkGraph()->getNumVertex(), path);
    auto t2 = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::microseconds>(t2 - t1);
    cout << "COST = " << cost << '\n';
    cout << "Tour: ";
    for (unsigned int i : path)
        cout << i << " -> ";
    cout << path[0] << "\nPlot time = " << duration.count() << " µs\n\n";
}

void Menu::backtrackingToy()
{
    TSP tspShipping("../data/Toy-Graphs/shipping.csv");
    TSP tspStadiums("../data/Toy-Graphs/stadiums.csv");
    TSP tspTourism("../data/Toy-Graphs/stadiums.csv");

    cout << "=================================================================================================\n\n"
         << "Shipping:\n\n";
    printBtMenu(tspShipping);
    cout << "=================================================================================================\n\n"
         << "Stadiums:\n\n";
    printBtMenu(tspStadiums);
    cout << "=================================================================================================\n\n"
         << "Tourism:\n\n";
    printBtMenu(tspTourism);

    cout << "=================================================================================================\n";
    goBackMainMenu();
}

void Menu::triangularApproximationToy()
{
    cout << "To be implemented" << endl;
}

void Menu::triangularApproximationRealWorld()
{
    cout << "To be implemented" << endl;
}
