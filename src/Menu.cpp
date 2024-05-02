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
    default:
    {
        clearScreen();
        cout << "Invalid option! Please try again:" << endl
             << endl;
        mainMenu();
    }
    }
}


void Menu::backtrackingToy() {
    TSP shipping_graph("../data/Toy-Graphs/shipping.csv");
    Graph<Node> *smallGraph = shipping_graph.getNetworkGraph();

    int n = shipping_graph.getNetworkGraph()->getNumVertex();
    cout << "n: " << n << endl;

    for (auto element: smallGraph->getVertexSet()) {
        if(element->getInfo().getId() == "0")
            element->setVisited(true);
        else
            element->setVisited(false);
    }

    int ans = INT_MAX;

    tspNetwork.tspBacktracking(*smallGraph, 0, n, 1, 0, ans);

    cout << ans << endl;
}

void Menu::triangularApproximationToy()
{
    cout << "To be implemented" << endl;
}

void Menu::triangularApproximationRealWorld()
{
    cout << "To be implemented" << endl;
}
