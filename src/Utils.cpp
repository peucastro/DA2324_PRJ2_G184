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
