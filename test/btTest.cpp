#include "../inc/TSP.hpp"
using namespace std;

int main()
{
    try
    {
        TSP tsp("../data/Toy-Graphs/shipping.csv");
        vector<vector<double>> dists = createAdjacencyMatrix(tsp.getNetworkGraph());
        vector<unsigned int> path;
        double cost = tsp.backtracking(dists, tsp.getNetworkGraph()->getNumVertex(), path);
        /*cout << "COST = " << cost << '\n';
        for (unsigned int i : path)
            cout << i << " -> ";
        cout << '\n';*/
    }
    catch (const exception &e)
    {
        cerr << e.what() << '\n';
        return -1;
    }

    return 0;
}
