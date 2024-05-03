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
    TSP tsp("../data/Toy-Graphs/shipping.csv");
    Graph<Node> *smallGraph = tsp.getNetworkGraph();

    int n = smallGraph->getNumVertex();

    unsigned int dists[14][14]{};
    unsigned int currentPath[n];
    unsigned int path[n];

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            dists[i][j] = std::numeric_limits<unsigned int>::max();
        }
    }

    for (auto element : smallGraph->getVertexSet()){
        for (auto edge : element->getAdj())
            dists[stoi(element->getInfo().getId())][stoi(edge->getDest()->getInfo().getId())] = edge->getDistance();
    }

    // Mark 0th node as visited
    currentPath[0] = 0;
    int ans = INT_MAX;

    tspNetwork.tspBacktracking(dists, n, 1, 0, currentPath, ans, path);

    cout << ans << endl;
    for(int i = 0; i < n - 1; i++){
        cout << path[i] << " " << path[i + 1] << " : " << dists[path[i]][path[i + 1]] << endl;
    }
}

void Menu::triangularApproximationToy()
{
    cout << "To be implemented" << endl;
}

void Menu::triangularApproximationRealWorld()
{
    cout << "To be implemented" << endl;
}
