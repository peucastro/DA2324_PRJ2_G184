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
        string source_str, target_str, dist_str;
        getline(getline(getline(iss, source_str, ','), target_str, ','), dist_str, '\r');

        double dist = stod(dist_str);

        Node source_node(source_str);
        Node target_node(target_str);

        network->addVertex(source_node);
        network->addVertex(target_node);

        Vertex<Node> *source_v = network->findVertex(source_node);
        Vertex<Node> *target_v = network->findVertex(target_node);

        source_v->addEdge(target_v, dist);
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

        float lat = stof(latitude);
        float lon = stof(longitude);
        // TODO
    }
}

TSP::~TSP()
{
    delete network;
}

Graph<Node> *TSP::getNetworkGraph() const
{
    return network;
}
