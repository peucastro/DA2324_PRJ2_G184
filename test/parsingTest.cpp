#include "../inc/TSP.hpp"
using namespace std;

// g++ -o parsingTest parsingTest.cpp ../src/Node.cpp ../src/TSP.cpp ../src/Utils.cpp

void parser1(const string graph_filename)
{
    TSP tsp(graph_filename);

    unsigned int edges_count = 0;
    for (Vertex<Node> *v : tsp.getNetworkGraph()->getVertexSet())
        edges_count += v->getAdj().size();

    cout << "graph " << graph_filename << ":\n"
         << "vertices count = " << tsp.getNetworkGraph()->getNumVertex() << '\n'
         << "edges count = " << edges_count << "\n\n";
}

void parser2(const string nodes_filename, const string edges_filename)
{
    TSP tsp(nodes_filename, edges_filename);

    unsigned int edges_count = 0;
    for (Vertex<Node> *v : tsp.getNetworkGraph()->getVertexSet())
        edges_count += v->getAdj().size();

    cout << "graph " << nodes_filename << ',' << edges_filename << ":\n"
         << "vertices count = " << tsp.getNetworkGraph()->getNumVertex() << '\n'
         << "edges count = " << edges_count << "\n\n";
}

void parser3(const string nodes_filename, const string edges_filename, const unsigned int &n)
{
    TSP tsp(nodes_filename, edges_filename, n);

    unsigned int edges_count = 0;
    for (Vertex<Node> *v : tsp.getNetworkGraph()->getVertexSet())
        edges_count += v->getAdj().size();

    cout << "graph " << nodes_filename << ',' << edges_filename << ":\n"
         << "vertices count = " << tsp.getNetworkGraph()->getNumVertex() << '\n'
         << "edges count = " << edges_count << "\n\n";
}

void parseToys()
{
    parser1("../data/Toy-Graphs/shipping.csv");
    parser1("../data/Toy-Graphs/stadiums.csv");
    parser1("../data/Toy-Graphs/tourism.csv");
}

void parseExtraFullyConnected()
{
    parser3("../data/Extra_Fully_Connected_Graphs/nodes.csv", "../data/Extra_Fully_Connected_Graphs/edges_25.csv", 25);
    parser3("../data/Extra_Fully_Connected_Graphs/nodes.csv", "../data/Extra_Fully_Connected_Graphs/edges_50.csv", 50);
    parser3("../data/Extra_Fully_Connected_Graphs/nodes.csv", "../data/Extra_Fully_Connected_Graphs/edges_75.csv", 75);
    parser3("../data/Extra_Fully_Connected_Graphs/nodes.csv", "../data/Extra_Fully_Connected_Graphs/edges_100.csv", 100);
}

void parseRealWorld()
{
    parser2("../data/Real-world-Graphs/graph1/nodes.csv", "../data/Real-world-Graphs/graph1/edges.csv");
    parser2("../data/Real-world-Graphs/graph2/nodes.csv", "../data/Real-world-Graphs/graph2/edges.csv");
    parser2("../data/Real-world-Graphs/graph3/nodes.csv", "../data/Real-world-Graphs/graph3/edges.csv");
}

int main()
{
    try
    {
        parseToys();
        parseExtraFullyConnected();
        parseRealWorld();
    }
    catch (const exception &e)
    {
        std::cerr << e.what() << '\n';
        return -1;
    }

    return 0;
}
