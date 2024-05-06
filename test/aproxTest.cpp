#include "../inc/TSP.hpp"
using namespace std;

// g++ aproxTest.cpp ../src/Node.cpp ../src/Utils.cpp ../src/TSP.cpp -o aproxTest

void approx(TSP &tsp)
{
    vector<vector<double>> dists = createAdjacencyMatrix(tsp.getNetworkGraph());
    vector<unsigned int> path(tsp.getNetworkGraph()->getNumVertex());
    double cost = tsp.t_Approximation(dists, tsp.getNetworkGraph()->getNumVertex(), path);
    cout << "COST = " << cost << '\n';
    for (unsigned int i : path)
        cout << i << " -> ";
    cout << '\n';
}

int main()
{
    try
    {
        cout << "shipping:\n";
        TSP tspShipping("../data/Toy-Graphs/shipping.csv");
        approx(tspShipping);
        cout << "stadiums:\n";
        TSP tspStadiums("../data/Toy-Graphs/stadiums.csv");
        approx(tspStadiums);
        cout << "tourism:\n";
        TSP tspTourism("../data/Toy-Graphs/tourism.csv");
        approx(tspTourism);

    }
    catch (const exception &e)
    {
        cerr << e.what() << '\n';
        return -1;
    }

    return 0;
}
