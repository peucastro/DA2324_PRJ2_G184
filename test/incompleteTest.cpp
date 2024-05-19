//
// Created by amand on 16/05/2024.
//

#include "../inc/TSP.hpp"
using namespace std;

void incomplete(TSP &tsp){
    vector<vector<double>> dists = createAdjacencyMatrix(tsp.getNetworkGraph());
    vector<unsigned int> path(tsp.getNetworkGraph()->getNumVertex());
    Vertex<Node> *src = tsp.getNetworkGraph()->findVertex(Node(0));
    double cost = tsp.tsp_incomplete(src, dists, tsp.getNetworkGraph()->getNumVertex(), path);
    cout << "COST = " << cost << '\n';
    for (int i=0; i< (path.size() - 1); i++)
        cout << path[i] << " -> ";
    cout << path[0] << '\n';
}

int main()
{
    try {
        cout << "stadiums:\n";
        TSP tspStadiums("../data/Toy-Graphs/stadiums.csv");
        incomplete(tspStadiums);

        cout << "ExtraFully25:\n";
        TSP tspExtra25("../data/Extra_Fully_Connected_Graphs/nodes.csv", "../data/Extra_Fully_Connected_Graphs/edges_25.csv", 25);
        incomplete(tspExtra25);

        //meu pc nn tankou
        cout << "real world 2:\n";
        TSP tspRealWorld2("../data/Real-world-Graphs/graph2/nodes.csv", "../data/Real-world-Graphs/graph2/edges.csv");
        incomplete(tspRealWorld2);
    }
    catch (const exception &e)
    {
        cerr << e.what() << '\n';
        return -1;
    }

    return 0;
}
