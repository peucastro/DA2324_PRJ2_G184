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
         << "[2] Check the triangular approximation algorithmic approach to the TSP for the small graphs." << endl
         << "[3] Check the triangular approximation algorithmic approach to the TSP for the real world graphs." << endl
         << "[4] Check the greedy algorithmic approach to the TSP for the small graphs." << endl
         << "[5] Check the greedy algorithmic approach to the TSP for the real world graphs." << endl
         << "[6] Check the incomplete graphs approach to the TSP for the toy graphs." << endl
         << "[7] Check the incomplete graphs approach to the TSP for the real world graphs." << endl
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
        triangularApproximationToy();
        break;
    }
    case 3:
    {
        clearScreen();
        triangularApproximationRealWorld();
        break;
    }
    case 4:
    {
        clearScreen();
        greedyToy();
        break;
    }
    case 5:
    {
        clearScreen();
        greedyRealWorld();
        break;
    }
    case 6:
    {
        clearScreen();
        cout << "Choose the origin node:" << endl;
        unsigned int src;
        cin >> src;
        clearScreen();
        incompleteToy(src);
        break;
    }
    case 7:
    {
        clearScreen();
        cout << "Choose the origin node:" << endl;
        unsigned int src;
        cin >> src;
        clearScreen();
        incompleteRealWorld(src);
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

pair<double, std::chrono::microseconds> printBtMenu(TSP &tsp)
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

    return make_pair(cost, duration);
}

void Menu::backtrackingToy()
{
    runnedBacktrackingToyFlag = true;
    TSP tspShipping("../data/Toy-Graphs/shipping.csv");
    TSP tspStadiums("../data/Toy-Graphs/stadiums.csv");
    TSP tspTourism("../data/Toy-Graphs/tourism.csv");

    cout << "=================================================================================================\n\n"
         << "Shipping:\n\n";
    btShipping = printBtMenu(tspShipping);
    cout << "=================================================================================================\n\n"
         << "Stadiums:\n\n";
    btStadiums = printBtMenu(tspStadiums);
    cout << "=================================================================================================\n\n"
         << "Tourism:\n\n";
    btTourism = printBtMenu(tspTourism);

    cout << "=================================================================================================\n";
    goBackMainMenu();
}

pair<double, std::chrono::microseconds> printApproxMenu(TSP &tsp, bool showPath)
{
    vector<vector<double>> dists = createAdjacencyMatrix(tsp.getNetworkGraph());
    vector<unsigned int> path(tsp.getNetworkGraph()->getNumVertex());
    auto t1 = chrono::high_resolution_clock::now();
    double cost = tsp.t_Approximation(dists, tsp.getNetworkGraph()->getNumVertex(), path);
    auto t2 = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::microseconds>(t2 - t1);
    cout << "COST = " << cost << '\n';
    if(showPath)
    {cout << "Tour: ";
    for (unsigned int i : path)
        cout << i << " -> ";
        cout << path[0] << '\n';}
    cout << "Plot time = " << duration.count() << " µs\n\n";

    return make_pair(cost, duration);
}

void Menu::triangularApproximationToy()
{
    if (!runnedBacktrackingToyFlag)
    {
        clearScreen();
        cout << "Please run the backtracking algorithm first!\n\n";
        mainMenu();
        return;
    }

    runnedApproxToyFlag = true;
    TSP tspStadiums("../data/Toy-Graphs/stadiums.csv");
    TSP tspTourism("../data/Toy-Graphs/tourism.csv");

    cout << "=================================================================================================\n\n"
         << "Stadiums:\n\n";
    approxStadiums = printApproxMenu(tspStadiums, true);
    cout << "=================================================================================================\n\n"
         << "Tourism:\n\n";
    approxTourism = printApproxMenu(tspTourism, true);
    cout << "\n=================================================================================================\n";

    cout << setw(10) << left << "Graph" << setw(25) << left << "Backtracking plot" << setw(35) << left << "Triangular Approximation plot" << setw(10) << left << "Difference\n";
    cout << setw(10) << left << "Stadiums" << setw(25) << left << btStadiums.second.count() << setw(35) << left << approxStadiums.second.count() << setw(10) << left << (approxStadiums.second - btStadiums.second).count() << '\n';
    cout << setw(10) << left << "Tourism" << setw(25) << left << btTourism.second.count() << setw(35) << left << approxTourism.second.count() << setw(10) << left << (approxTourism.second - btTourism.second).count() << '\n';
    cout << "\n=================================================================================================\n";

    cout << setw(10) << left << "Graph" << setw(25) << left << "Backtracking cost" << setw(35) << left << "Triangular Approximation cost" << setw(10) << left << "Difference\n";
    cout << setw(10) << left << "Stadiums" << setw(25) << left << btStadiums.first << setw(35) << left << approxStadiums.first << setw(10) << left << (approxStadiums.first - btStadiums.first) << '\n';
    cout << setw(10) << left << "Tourism" << setw(25) << left << btTourism.first << setw(35) << left << approxTourism.first << setw(10) << left << (approxTourism.first - btTourism.first) << '\n';
    cout << "\n=================================================================================================\n";

    goBackMainMenu();
}

void Menu::triangularApproximationRealWorld()
{
    runnedApproxRealWorldFlag = true;
    TSP tspRealWorld1("../data/Real-world-Graphs/graph1/nodes.csv", "../data/Real-world-Graphs/graph1/edges.csv");
    TSP tspRealWorld2("../data/Real-world-Graphs/graph2/nodes.csv", "../data/Real-world-Graphs/graph2/edges.csv");
    TSP tspRealWorld3("../data/Real-world-Graphs/graph3/nodes.csv", "../data/Real-world-Graphs/graph3/edges.csv");

    cout << "=================================================================================================\n\n"
         << "Real World 1:\n\n";
    approxReal1 = printApproxMenu(tspRealWorld1, false);
    cout << "=================================================================================================\n\n"
         << "Real World 2:\n\n";
    approxReal2 = printApproxMenu(tspRealWorld2, false);
    cout << "=================================================================================================\n\n"
         << "Real World 3:\n\n";
    approxReal3 = printApproxMenu(tspRealWorld3, false);
    cout << "\n=================================================================================================\n";

    goBackMainMenu();
}

pair<double, std::chrono::microseconds> printGreedyMenu(TSP &tsp, bool showPath)
{
    vector<vector<double>> dists = createAdjacencyMatrix(tsp.getNetworkGraph());
    vector<unsigned int> path(tsp.getNetworkGraph()->getNumVertex());
    auto t1 = chrono::high_resolution_clock::now();
    double cost = tsp.tsp_greedy(dists, tsp.getNetworkGraph()->getNumVertex(), path);
    auto t2 = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::microseconds>(t2 - t1);
    cout << "COST = " << cost << '\n';
    if(showPath)
    {cout << "Tour: ";
    for (unsigned int i : path)
        cout << i << " -> ";
        cout << path[0] << '\n';}
    cout << "Plot time = " << duration.count() << " µs\n\n";

    return make_pair(cost, duration);
}

void Menu::greedyToy()
{
    if (!runnedApproxToyFlag)
    {
        clearScreen();
        cout << "Please run the approximation algorithm first!\n\n";
        mainMenu();
        return;
    }

    TSP tspStadiums("../data/Toy-Graphs/stadiums.csv");
    TSP tspTourism("../data/Toy-Graphs/tourism.csv");

    cout << "=================================================================================================\n\n"
         << "Stadiums:\n\n";
    greedyStadiums = printGreedyMenu(tspStadiums, true);
    cout << "=================================================================================================\n\n"
         << "Tourism:\n\n";
    greedyTourism = printGreedyMenu(tspTourism, true);
    cout << "\n=================================================================================================\n";

    cout << setw(10) << left << "Graph" << setw(25) << left << "Triangular approx plot" << setw(35) << left << "Greedy plot" << setw(10) << left << "Difference\n";
    cout << setw(10) << left << "Stadiums" << setw(25) << left << approxStadiums.second.count() << setw(35) << left << greedyStadiums.second.count() << setw(10) << left << (approxStadiums.second - greedyStadiums.second).count() << '\n';
    cout << setw(10) << left << "Tourism" << setw(25) << left << approxTourism.second.count() << setw(35) << left << greedyTourism.second.count() << setw(10) << left << (approxTourism.second - greedyTourism.second).count() << '\n';
    cout << "\n=================================================================================================\n";

    cout << setw(10) << left << "Graph" << setw(25) << left << "Triangular approx cost" << setw(35) << left << "Greedy cost" << setw(10) << left << "Difference\n";
    cout << setw(10) << left << "Stadiums" << setw(25) << left << approxStadiums.first << setw(35) << left << greedyStadiums.first << setw(10) << left << (approxStadiums.first - greedyStadiums.first) << '\n';
    cout << setw(10) << left << "Tourism" << setw(25) << left << approxTourism.first << setw(35) << left << greedyTourism.first << setw(10) << left << (approxTourism.first - greedyTourism.first) << '\n';
    cout << "\n=================================================================================================\n";

    goBackMainMenu();
}

void Menu::greedyRealWorld()
{
    if (!runnedApproxRealWorldFlag)
    {
        clearScreen();
        cout << "Please run the approximation algorithm first!\n\n";
        mainMenu();
        return;
    }

    TSP tspRealWorld1("../data/Real-world-Graphs/graph1/nodes.csv", "../data/Real-world-Graphs/graph1/edges.csv");
    TSP tspRealWorld2("../data/Real-world-Graphs/graph2/nodes.csv", "../data/Real-world-Graphs/graph2/edges.csv");
    TSP tspRealWorld3("../data/Real-world-Graphs/graph3/nodes.csv", "../data/Real-world-Graphs/graph3/edges.csv");

    cout << "=================================================================================================\n\n"
         << "Real World 1:\n\n";
    greedyReal1 = printGreedyMenu(tspRealWorld1, false);
    cout << "=================================================================================================\n\n"
         << "Real World 2:\n\n";
    greedyReal2 = printGreedyMenu(tspRealWorld2, false);
    cout << "=================================================================================================\n\n"
         << "Real World 3:\n\n";
    greedyReal3 = printGreedyMenu(tspRealWorld3, false);
    cout << "\n=================================================================================================\n";

    cout << setw(10) << left << "Graph" << setw(25) << left << "Triangular approx plot" << setw(35) << left << "Greedy plot" << setw(10) << left << "Difference\n";
    cout << setw(10) << left << "Real 1" << setw(25) << left << approxReal1.second.count() << setw(35) << left << greedyReal1.second.count() << setw(10) << left << (approxReal1.second - greedyReal1.second).count() << '\n';
    cout << setw(10) << left << "Real 2" << setw(25) << left << approxReal2.second.count() << setw(35) << left << greedyReal2.second.count() << setw(10) << left << (approxReal2.second - greedyReal2.second).count() << '\n';
    cout << setw(10) << left << "Real 3" << setw(25) << left << approxReal3.second.count() << setw(35) << left << greedyReal3.second.count() << setw(10) << left << (approxReal3.second - greedyReal3.second).count() << '\n';
    cout << "\n=================================================================================================\n";

    cout << setw(10) << left << "Graph" << setw(25) << left << "Triangular approx cost" << setw(35) << left << "Greedy cost" << setw(10) << left << "Difference\n";
    cout << setw(10) << left << "Real 1" << setw(25) << left << approxReal1.first << setw(35) << left << greedyReal1.first << setw(10) << left << (approxReal1.first - greedyReal1.first) << '\n';
    cout << setw(10) << left << "Real 2" << setw(25) << left << approxReal2.second.count() << setw(35) << left << greedyReal2.first << setw(10) << left << (approxReal2.first - greedyReal2.first) << '\n';
    cout << setw(10) << left << "Real 3" << setw(25) << left << approxReal3.first << setw(35) << left << greedyReal3.first << setw(10) << left << (approxReal3.first - greedyReal3.first) << '\n';
    cout << "\n=================================================================================================\n";

    goBackMainMenu();
}
void Menu::incompleteToy(unsigned int src){
    TSP tspShipping("../data/Toy-Graphs/shipping.csv");
    TSP tspStadiums("../data/Toy-Graphs/stadiums.csv");
    TSP tspTourism("../data/Toy-Graphs/tourism.csv");

    Node source(src);
    Vertex<Node>* origin = tspStadiums.getNetworkGraph()->findVertex(source);
    if(origin == nullptr){
        clearScreen();
        cout << "Invalid node!" << endl;
        goBackMainMenu();
    }


    cout << "=================================================================================================\n\n"
         << "Stadiums:\n\n";
    incompleteStadiums = printIncompleteMenu(tspStadiums, origin ,true);
    cout << "=================================================================================================\n\n"
         << "Tourism:\n\n";
    incompleteTourism = printIncompleteMenu(tspTourism, origin ,true);
    cout << "\n=================================================================================================\n";
    cout << "=================================================================================================\n\n"
         << "Shipping:\n\n";
    incompleteShipping = printIncompleteMenu(tspShipping, origin ,true);
    cout << "\n=================================================================================================\n";

    goBackMainMenu();
}
void Menu::incompleteRealWorld(unsigned int src){
    TSP tspRealWorld1("../data/Real-world-Graphs/graph1/nodes.csv", "../data/Real-world-Graphs/graph1/edges.csv");
    TSP tspRealWorld2("../data/Real-world-Graphs/graph2/nodes.csv", "../data/Real-world-Graphs/graph2/edges.csv");
    TSP tspRealWorld3("../data/Real-world-Graphs/graph3/nodes.csv", "../data/Real-world-Graphs/graph3/edges.csv");

    Node source(src);
    Vertex<Node>* origin = tspRealWorld1.getNetworkGraph()->findVertex(source);
    if(origin == nullptr){
        clearScreen();
        cout << "Invalid node!" << endl;
        goBackMainMenu();
    }

    cout << "=================================================================================================\n\n"
         << "Real World 1:\n\n";
    incompleteReal1 = printIncompleteMenu(tspRealWorld1, origin ,false);
    cout << "=================================================================================================\n\n"
         << "Real World 2:\n\n";
    incompleteReal2= printIncompleteMenu(tspRealWorld2, origin ,false);
    cout << "=================================================================================================\n\n"
         << "Shipping:\n\n";
    incompleteReal3 = printIncompleteMenu(tspRealWorld3, origin ,false);
    cout << "\n=================================================================================================\n";


    goBackMainMenu();
}
std::pair<double, std::chrono::microseconds> printIncompleteMenu(TSP &tsp, Vertex<Node>* src, bool showPath){

    vector<vector<double>> dists = createAdjacencyMatrix(tsp.getNetworkGraph());
    vector<unsigned int> path(tsp.getNetworkGraph()->getNumVertex());
    auto t1 = chrono::high_resolution_clock::now();
    double cost = tsp.tsp_incomplete(src,dists, tsp.getNetworkGraph()->getNumVertex(), path);
    auto t2 = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::microseconds>(t2 - t1);
    cout << "COST = " << cost << '\n';
    if(showPath)
    {cout << "Tour: ";
    for (unsigned int i : path)
        cout << i << " -> ";
        cout << path[0] << '\n';}
    cout << "Plot time = " << duration.count() << " µs\n\n";

    return make_pair(cost, duration);

}
