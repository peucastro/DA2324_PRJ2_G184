#include "../inc/TSP.hpp"
using namespace std;

// g++ greedyTest.cpp ../src/Node.cpp ../src/Utils.cpp ../src/TSP.cpp -o greedyTest

void greedy(TSP &tsp)
{
    vector<vector<double>> dists = createAdjacencyMatrix(tsp.getNetworkGraph());
    vector<unsigned int> path(tsp.getNetworkGraph()->getNumVertex());
    double cost = tsp.tsp_greedy(dists, tsp.getNetworkGraph()->getNumVertex(), path);
    cout << "COST = " << cost << '\n';
    for (int i=0; i< (path.size() - 1); i++)
        cout << path[i] << " -> ";
    cout << path[0] << '\n';
}

int main()
{
    try
    {

        cout << "stadiums:\n";
        TSP tspStadiums("../data/Toy-Graphs/stadiums.csv");
        greedy(tspStadiums);
        cout << "tourism:\n";
        TSP tspTourism("../data/Toy-Graphs/tourism.csv");
        greedy(tspTourism);
        cout << "ExtraFully25:\n";
        TSP tspExtra25("../data/Extra_Fully_Connected_Graphs/nodes.csv", "../data/Extra_Fully_Connected_Graphs/edges_25.csv", 25);
        greedy(tspExtra25);
        cout << "ExtraFully50:\n";
        TSP tspExtra50("../data/Extra_Fully_Connected_Graphs/nodes.csv", "../data/Extra_Fully_Connected_Graphs/edges_50.csv", 50);
        greedy(tspExtra50);

    }
    catch (const exception &e)
    {
        cerr << e.what() << '\n';
        return -1;
    }

    return 0;
}
