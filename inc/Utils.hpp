#include <math.h>
#include <limits.h>
#include "Node.hpp"
#include "Graph.hpp"
#include "MutablePriority.hpp"


std::vector<std::vector<double>> createAdjacencyMatrix(const Graph<Node> *g);

void tspRec(std::vector<std::vector<double>> dists, unsigned int n, unsigned int curI, double curDist, std::vector<unsigned int> curPath,
            double &minDist, std::vector<unsigned int> &path);
double haversineDistance(double lat1, double lon1, double lat2, double lon2);

Graph<Node> *prim(Graph<Node> *g);

Graph<Node> *findShorestPath(Graph<Node> *g);
