#include "Node.hpp"
#include "Graph.hpp"

std::vector<std::vector<double>> createAdjacencyMatrix(const Graph<Node> *g);

void tspRec(std::vector<std::vector<double>> dists, unsigned int n, unsigned int curI, double curDist, std::vector<unsigned int> curPath,
            double &minDist, std::vector<unsigned int> &path);
