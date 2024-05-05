#include "../inc/Utils.hpp"
using namespace std;

vector<vector<double>> createAdjacencyMatrix(const Graph<Node> *g)
{
    vector<vector<double>> adjMatrix(g->getNumVertex(), vector<double>(g->getNumVertex(), INF));

    for (Vertex<Node> *v : g->getVertexSet())
        for (Edge<Node> *e : v->getAdj())
            adjMatrix[v->getInfo().getId()][e->getDest()->getInfo().getId()] = e->getDistance();

    return adjMatrix;
}

void tspRec(vector<vector<double>> dists, unsigned int n, unsigned int curI, double curDist, vector<unsigned int> curPath,
            double &minDist, vector<unsigned int> &path)
{
    if (curI == n)
    {
        curDist += dists[curPath[n - 1]][curPath[0]];
        if (curDist < minDist)
        {
            minDist = curDist;
            for (unsigned int i = 0; i < n; i++)
            {
                path[i] = curPath[i];
            }
        }
        return;
    }
    else
    {
        for (unsigned int i = 1; i < n; i++)
        {
            if (curDist + dists[curPath[curI - 1]][i] <= minDist)
            {
                bool isNewNode = true;
                for (int j = 1; j < curI; j++)
                {
                    if (curPath[j] == i)
                    {
                        isNewNode = false;
                        break;
                    }
                }
                if (isNewNode)
                {
                    curPath[curI] = i;
                    tspRec(dists, n, curI + 1, curDist + dists[curPath[curI - 1]][curPath[curI]], curPath, minDist,
                           path);
                }
            }
        }
    }
}

double haversineDistance(double lat1, double lon1, double lat2, double lon2)
{
    const double earthRadius = 6371.0;

    double diffLat = (lat2 - lat1) * M_PI / 180.0;
    double diffLon = (lon2 - lon1) * M_PI / 180.0;

    lat1 = (lat1)*M_PI / 180.0;
    lat2 = (lat2)*M_PI / 180.0;

    double a = pow(sin(diffLat / 2), 2) + pow(sin(diffLon / 2), 2) * cos(lat1) * cos(lat2);
    double c = 2 * asin(sqrt(a));

    return earthRadius * c;
}