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

        Edge<Node> edge_temp(v1, v2, dist);
        Edge<Node> edge_temp_(v2, v1, dist);
        edges.insert(edge_temp);
        edges.insert(edge_temp_);
        network->addEdge(Node(origin), Node(dest), dist);
        network->addEdge(Node(dest), Node(origin), dist);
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

        network->addEdge(Node(origin), Node(dest), dist);
        network->addEdge(Node(dest), Node(origin), dist);

        Vertex<Node> *v1 = network->findVertex(Node(origin));
        Vertex<Node> *v2 = network->findVertex(Node(dest));

        Edge<Node> edge_temp(v1, v2, dist);
        Edge<Node> edge_temp_(v2, v1, dist);
        edges.insert(edge_temp);
        edges.insert(edge_temp_);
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
    std::map<int, int> visitedRouteList;
    std::vector<int> currPath;
    int i = 0;

    visitedRouteList[0] = 1;

    currPath.push_back(0);

    while (currPath.size() < n)
    {
        double j = -1;
        double min = INF;

        for (int k = 0; k < n; ++k)
        {
            if (k != i && visitedRouteList[k] == 0 && dists[i][k] < min)
            {
                min = dists[i][k];
                j = k;
            }
        }

        if (j == -1)
        {
            for (int k = 0; k < n; ++k)
            {
                if (visitedRouteList[k] == 0 && dists[i][k] < min)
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
                if (visitedRouteList[k] == 0)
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

        if (min == INF)
        {
            throw runtime_error("NO SUITABLE TOUR FOUND!");
            return -1;
        }

        currPath.push_back(j);
        sum += min;
        visitedRouteList[j] = 1;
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

Graph<Node> TSP::tsp_incomplete(std::vector<std::vector<double>> dists, unsigned int n, std::vector<unsigned int> &path){

    Graph<Node> graph_temp;

    for (auto &element : edges) {
        graph_temp.addVertex(element.getOrig()->getInfo());
        graph_temp.addVertex(element.getDest()->getInfo());

        graph_temp.addEdge(element.getOrig()->getInfo(), element.getDest()->getInfo(), element.getDistance());

        bool cycle = false;
        for (auto& vertex: network->getVertexSet()) {
            for (auto& edge_current: vertex->getAdj()) {
                if (edge_current->getOrig()->getInfo() == element.getOrig()->getInfo() && edge_current->getDest()->getInfo() == element.getDest()->getInfo()){
                    cycle = true;
                    break;
                }
            }
        }

        if (cycle) continue;

        Edge<Node> currentEdge = element;
        bool visited[n];
        bool doesCycle = false;
        while (true){
            if(visited[currentEdge.getDest()->getInfo().getId()]){
                doesCycle = true;
                break;
            }
            visited[currentEdge.getOrig()->getInfo().getId()] = true;
            visited[currentEdge.getDest()->getInfo().getId()] = true;

            bool found = false;
            for (auto vertex : graph_temp.getVertexSet()){
                for(auto edge : vertex->getAdj()){
                    if (edge->getDest()->getInfo() == currentEdge.getDest()->getInfo()) {
                        currentEdge = *edge;
                        found = true;
                        break;
                    }
                }

            }
            if(!found) break;
        }
        if(doesCycle) continue;
    }

    for (auto vertex : graph_temp.getVertexSet()){
        for(auto edge : vertex->getAdj()){
            cout << edge->getOrig()->getInfo().getId() << " takes " << edge->getDistance() << " to get to " << edge->getDest()->getInfo().getId() << endl;
        }
    }

    return graph_temp;
}
