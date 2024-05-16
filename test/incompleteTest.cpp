//
// Created by amand on 16/05/2024.
//

#include "../inc/TSP.hpp"
using namespace std;

void incomplete(TSP &tsp){
    vector<vector<double>> dists = createAdjacencyMatrix(tsp.getNetworkGraph());
    vector<unsigned int> path(tsp.getNetworkGraph()->getNumVertex());
    tsp.tsp_incomplete(dists, tsp.getNetworkGraph()->getNumVertex(), path);
}

int main()
{
    try {
        cout << "stadiums:\n";
        TSP tspStadiums("../data/Toy-Graphs/stadiums.csv");
        incomplete(tspStadiums);
    }
    catch (const exception &e)
    {
        cerr << e.what() << '\n';
        return -1;
    }

    return 0;
}
