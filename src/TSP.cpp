#include "../inc/TSP.hpp"
using namespace std;

TSP::TSP() {}

TSP::TSP(const std::string graph_filename)
{
    network = new Graph<Node>();
    string line;

    // Parse file
    ifstream graph_file(graph_filename);
    if (!graph_file.is_open())
        throw runtime_error("Graph file does not exist!");

    getline(graph_file, line);
    while (getline(graph_file, line))
    {
        istringstream iss(line);
        string origin, dest, dist_str;
        getline(getline(getline(iss, origin, ','), dest, ','), dist_str, '\r');

        double dist = stod(dist_str);

        Node source_node(origin);
        Node target_node(dest);

        network->addVertex(source_node);
        network->addVertex(target_node);

        network->addEdge(source_node, target_node, dist);
    }
    graph_file.close();
}

TSP::TSP(const std::string nodes_filename, const std::string edges_filename)
{
    network = new Graph<Node>();
    string line;

    ifstream nodes_file(nodes_filename);
    if (!nodes_file.is_open())
        throw runtime_error("Nodes file does not exist!");
    ifstream edges_file(edges_filename);
    if (!edges_file.is_open())
        throw runtime_error("Edges file does not exist!");
    getline(nodes_file, line);
    getline(edges_file, line);

    while (getline(nodes_file, line))
    {
        istringstream iss(line);
        string id, latitude, longitude;
        getline(getline(getline(iss, id, ','), latitude, ','), longitude, '\r');

        double lat = stod(latitude);
        double lon = stod(longitude);

        Node new_node(id, lat, lon);
        network->addVertex(new_node);
    }

    while (getline(edges_file, line))
    {
        istringstream iss(line);
        string origin, dest, dist_str;
        getline(getline(getline(iss, origin, ','), dest, ','), dist_str, '\r');

        Node origin_node(origin);
        Node dest_node(dest);
        double dist = stod(dist_str);

        network->addEdge(origin_node, dest_node, dist);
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

    if (count == n){
        for (auto edge : curNode->getAdj()){
            if (edge->getDest()->getInfo().getId() == "0"){
                ans = min(ans, int(cost + edge->getDistance()));
                return;
            }
        }
    }

    for (int i = 0; i < n; i++) {
        Node iNode(to_string(i));
        Vertex<Node> *i_Node = network.findVertex(iNode);
        if (!i_Node->isVisited()) {
            for (auto edge : curNode->getAdj()) {
                if (edge->getDest()->getInfo().getId() == to_string(i)) {
                    // Mark as visited
                    curNode->setVisited(true);
                    cout << count << endl;
                    tspBacktracking(network, i, n, count + 1, cost + edge->getDistance(), ans);

                    // Mark ith node as unvisited
                    curNode->setVisited(false);
                }
            }
        }
    }
}
