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
    Graph<Node> *smallGraph = tspNetwork.getNetworkGraph();
    Vertex<Node> *current_node = smallGraph->findVertex(to_string(0));

    int n = smallGraph->getNumVertex();

    vector<bool> v(n);
    for (int i = 0; i < n; i++)
        v[i] = false;

    for (auto element: smallGraph->getVertexSet()) {
        element->setVisited(false);
    }

    // Mark 0th node as visited
    current_node->setVisited(true);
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
