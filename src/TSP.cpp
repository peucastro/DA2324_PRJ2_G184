#include "../inc/TSP.hpp"
using namespace std;

TSP::TSP() {}

TSP::TSP(const string &graph_filename)
{
    network = new Graph<Node>();

    ifstream graph_file(graph_filename);
    if (!graph_file.is_open())
        throw runtime_error("Graph file does not exist!");

    string line;

    // Skip header line
    getline(graph_file, line);

    // Temporary storage for node values
    string origin_str, dest_str, dist_str;
    unsigned int origin, dest;
    double dist;

    // Parse edges line by line
    while (getline(graph_file, line))
    {
        istringstream iss(line);
        getline(iss, origin_str, ',');
        getline(iss, dest_str, ',');
        getline(iss, dist_str, '\r');

        origin = stoi(origin_str);
        dest = stoi(dest_str);
        dist = stod(dist_str);

        network->addVertex(Node(origin));
        network->addVertex(Node(dest));

        Vertex<Node> *v1 = network->findVertex(Node(origin));
        Vertex<Node> *v2 = network->findVertex(Node(dest));

        network->addBidirectionalEdge(Node(origin), Node(dest), dist);
    }

    graph_file.close();
}

TSP::TSP(const string &nodes_filename, const string &edges_filename)
{
    network = new Graph<Node>();

    ifstream nodes_file(nodes_filename);
    if (!nodes_file.is_open())
        throw runtime_error("Nodes file does not exist!");

    ifstream edges_file(edges_filename);
    if (!edges_file.is_open())
        throw runtime_error("Edges file does not exist!");

    // Skip header lines
    string line;
    getline(nodes_file, line);
    getline(edges_file, line);

    // Temporary storage for node and edge values
    string id_str, lon_str, lat_str, origin_str, dest_str, dist_str;
    unsigned int id, origin, dest;
    double dist, lon, lat;

    // Parse nodes
    while (getline(nodes_file, line))
    {
        istringstream iss(line);
        getline(iss, id_str, ',');
        getline(iss, lon_str, ',');
        getline(iss, lat_str, '\r');

        id = stoi(id_str);
        lon = stod(lon_str);
        lat = stod(lat_str);

        network->addVertex(Node(id, lon, lat));
    }

    // Parse edges
    while (getline(edges_file, line))
    {
        istringstream iss(line);
        getline(iss, origin_str, ',');
        getline(iss, dest_str, ',');
        getline(iss, dist_str, '\r');

        origin = stoi(origin_str);
        dest = stoi(dest_str);
        dist = stod(dist_str);

        network->addBidirectionalEdge(Node(origin), Node(dest), dist);
    }

    nodes_file.close();
    edges_file.close();
}

TSP::TSP(const string &nodes_filename, const string &edges_filename, const unsigned int &n)
{
    network = new Graph<Node>();
    unsigned int nodes_count = n;

    ifstream nodes_file(nodes_filename);
    if (!nodes_file.is_open())
        throw runtime_error("Nodes file does not exist!");

    ifstream edges_file(edges_filename);
    if (!edges_file.is_open())
        throw runtime_error("Edges file does not exist!");

    // Skip header lines
    string line;
    getline(nodes_file, line);
    getline(edges_file, line);

    // Temporary storage for node and edge values
    string id_str, lon_str, lat_str, origin_str, dest_str, dist_str;
    unsigned int id, origin, dest;
    double dist, lon, lat;

    // Parse nodes
    while (getline(nodes_file, line) && nodes_count > 0)
    {
        istringstream iss(line);
        getline(iss, id_str, ',');
        getline(iss, lon_str, ',');
        getline(iss, lat_str, '\r');

        id = stoi(id_str);
        lon = stod(lon_str);
        lat = stod(lat_str);

        network->addVertex(Node(id, lon, lat));
        --nodes_count;
    }

    // Parse edges
    while (getline(edges_file, line))
    {
        istringstream iss(line);
        getline(iss, origin_str, ',');
        getline(iss, dest_str, ',');
        getline(iss, dist_str, '\r');

        origin = stoi(origin_str);
        dest = stoi(dest_str);
        dist = stod(dist_str);

        network->addEdge(Node(origin), Node(dest), dist);
        network->addEdge(Node(dest), Node(origin), dist);
    }

    nodes_file.close();
    edges_file.close();
}

TSP::~TSP()
{
    delete network;
}

Graph<Node> *TSP::getNetworkGraph() const
{
    return network;
}

double TSP::backtracking(vector<vector<double>> dists, unsigned int n, vector<unsigned int> &path)
{
    vector<unsigned int> currPath(n);
    double minDist = INF;
    currPath[0] = 0;

    tspRec(dists, n, 1, 0, currPath, minDist, path);

    return minDist;
}

double TSP::t_Approximation(std::vector<std::vector<double>> dists, unsigned int n, std::vector<unsigned int> &path)
{
    path.clear();
    double minDist = 0.0;

    Graph<Node> *mst = prim(network);

    vector<Node> preOrder = mst->dfs(Node(0));
    preOrder.push_back(Node(0));

    auto it = preOrder.begin();
    for (it; it != preOrder.end() - 1; ++it)
    {
        path.push_back(it->getId());
        double dist = INF;
        Vertex<Node> *orig = network->findVertex(*it);
        Vertex<Node> *dest = network->findVertex(*(it + 1));

        for (Edge<Node> *e : orig->getAdj())
        {
            if (e->getDest() == dest)
            {
                dist = e->getDistance();
                break;
            }
        }

        if (dist != INF)
            minDist += dist;
        else
            minDist += haversineDistance(orig->getInfo().getLatitude(), orig->getInfo().getLongitude(), dest->getInfo().getLatitude(), dest->getInfo().getLongitude());
    }

    return minDist;
}

double TSP::tsp_greedy(std::vector<std::vector<double>> dists, unsigned int n, std::vector<unsigned int> &path)
{
    double sum = 0;
    std::vector<int> currPath;
    int i = 0;

    network->findVertex(Node(0))->setVisited(true);
    currPath.push_back(0);

    while (currPath.size() < n)
    {
        double j = -1;
        double min = INF;

        for (int k = 0; k < n; ++k)
        {
            if (k != i && !network->findVertex(Node(k))->isVisited() && dists[i][k] < min)
            {
                min = dists[i][k];
                j = k;
            }
        }

        if (j == -1)
        {
            for (int k = 0; k < n; ++k)
            {
                if (!network->findVertex(Node(k))->isVisited() && dists[i][k] < min)
                {
                    min = dists[i][k];
                    j = k;
                }
            }
        }

        double currDist;
        if (min == INF)
        {
            for (int k = 0; k < n; ++k)
            {
                currDist = INF;
                if (!network->findVertex(Node(k))->isVisited())
                {
                    Vertex<Node> *src = network->findVertex(Node(i));
                    Vertex<Node> *dest = network->findVertex(Node(k));

                    currDist = haversineDistance(src->getInfo().getLatitude(), src->getInfo().getLatitude(), dest->getInfo().getLatitude(), dest->getInfo().getLatitude());

                    if (currDist < min)
                    {
                        min = currDist;
                        j = k;
                    }
                }
            }
        }

        currPath.push_back(j);
        sum += min;
        network->findVertex(Node(j))->setVisited(true);
        i = j;
    }

    currPath.push_back(0);
    if (dists[i][0] < INF)
        sum += dists[i][0];
    else
    {
        Vertex<Node> *src = network->findVertex(Node(i));
        Vertex<Node> *dest = network->findVertex(Node(0));

        sum += haversineDistance(src->getInfo().getLatitude(), src->getInfo().getLatitude(), dest->getInfo().getLatitude(), dest->getInfo().getLatitude());
    }

    path.clear();
    for (int vertex : currPath)
    {
        path.push_back(vertex);
    }

    return sum;
}

double TSP::tsp_incomplete(Vertex<Node> *src, vector<vector<double>> dists, unsigned int n, vector<unsigned int> &path)
{
    double sum = 0;
    vector<unsigned int> currPath;
    int i = 0;

    src->setVisited(true);
    currPath.push_back(src->getInfo().getId());

    unsigned int aux = 0;
    while (aux < n)
    {
        double j = -1;
        double min = INF;

        for (int k = 0; k < n; ++k)
        {
            if (k != i && !network->findVertex(Node(k))->isVisited() && dists[i][k] < min)
            {
                min = dists[i][k];
                j = k;
            }
        }

        if (j == -1)
        {
            for (int k = 0; k < n; ++k)
            {
                if (!network->findVertex(Node(k))->isVisited() && dists[i][k] < min)
                {
                    min = dists[i][k];
                    j = k;
                }
            }
        }

        if (min < INF)
        {
            currPath.push_back(j);
            sum += min;
            network->findVertex(Node(j))->setVisited(true);
            i = j;
        }

        ++aux;
    }

    while (dists[i][src->getInfo().getId()] == INF)
    {
        currPath.pop_back();
        i = currPath.back();
    }

    currPath.push_back(src->getInfo().getId());
    sum += dists[i][src->getInfo().getId()];

    path.clear();
    for (int vertex : currPath)
    {
        path.push_back(vertex);
    }

    return sum;
}
