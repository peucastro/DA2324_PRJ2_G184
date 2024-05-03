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
    string origin, dest, dist_str;
    double dist;

    // Parse edges line by line
    while (getline(graph_file, line))
    {
        istringstream iss(line);
        getline(iss, origin, ',');
        getline(iss, dest, ',');
        getline(iss, dist_str, '\r');
        dist = stod(dist_str);

        network->addVertex(Node(origin));
        network->addVertex(Node(dest));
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
    string id, lon_str, lat_str, origin, dest, dist_str;
    double dist, lon, lat;

    // Parse nodes
    while (getline(nodes_file, line))
    {
        istringstream iss(line);
        getline(iss, id, ',');
        getline(iss, lon_str, ',');
        getline(iss, lat_str, '\r');
        lon = stod(lon_str);
        lat = stod(lat_str);

        network->addVertex(Node(id, lon, lat));
    }

    // Parse edges
    while (getline(edges_file, line))
    {
        istringstream iss(line);
        getline(iss, origin, ',');
        getline(iss, dest, ',');
        getline(iss, dist_str, '\r');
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

void TSP::tspBacktracking(Graph<Node> network, int currPos, int n, int count, int cost, int& ans) const{

    Node currentNode(to_string(currPos));
    Vertex<Node> *curNode = network.findVertex(currentNode);

    if (count == n && !curNode->isVisited()) {
        for (auto edge : curNode->getAdj()){
            if (edge->getDest()->getInfo().getId() == "0"){
                ans = min(ans, int(cost + edge->getDistance()));
                return;
            }
        }
    }

    for (int i = 0; i < n; i++) {
        if (!curNode->isVisited()) {
            for (auto edge : curNode->getAdj()) {
                if (edge->getDest()->getInfo().getId() == "0") {
                    // Mark as visited
                    curNode->setVisited(true);
                    tspBacktracking(network, i, n, count + 1, cost + edge->getDistance(), ans);

                    // Mark ith node as unvisited
                    curNode->setVisited(false);
                }
            }
        }
    }
}
