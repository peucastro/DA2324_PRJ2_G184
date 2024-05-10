#include "../inc/TSP.hpp"
using namespace std;

// g++ btTest.cpp ../src/Node.cpp ../src/Utils.cpp ../src/TSP.cpp -o btTest

void bt(TSP &tsp)
{
    vector<vector<double>> dists = createAdjacencyMatrix(tsp.getNetworkGraph());
    vector<unsigned int> path(tsp.getNetworkGraph()->getNumVertex());
    double cost = tsp.backtracking(dists, tsp.getNetworkGraph()->getNumVertex(), path);
    cout << "COST = " << cost << '\n';
    for (unsigned int i : path)
        cout << i << " -> ";
    cout << path[0] << '\n';
}
/*
int main()
{
    try
    {
        cout << "shipping:\n";
        TSP tspShipping("../data/Toy-Graphs/shipping.csv");
        bt(tspShipping);
        cout << "stadiums:\n";
        TSP tspStadiums("../data/Toy-Graphs/stadiums.csv");
        bt(tspStadiums);
        cout << "tourism:\n";
        TSP tspTourism("../data/Toy-Graphs/tourism.csv");
        bt(tspTourism);

    }
    catch (const exception &e)
    {
        cerr << e.what() << '\n';
        return -1;
    }

    return 0;
}*/
