#ifndef TSP_HPP
#define TSP_HPP

#include "Graph.hpp"
#include "Node.hpp"
#include <unordered_map>
#include <fstream>
#include <sstream>
#include <filesystem>

class TSP
{
public:
    /**
     * @brief Default constructor for the TSP class.
     */
    TSP();

    /**
     * @brief Constructor for the TSP class.
     * This constructor initializes a tsp network graph by parsing data from provided files.
     *
     * @param graph_filename The filename of the CSV file containing our graph data.
     */
    TSP(const std::string &graph_filename);

    /**
     * @brief Constructor for the TSP class.
     * This constructor initializes a tsp network graph by parsing data from provided files.
     *
     * @param nodes_filename The filename of the CSV file containing the graph nodes.
     * @param edges_filename The filename of the CSV file containing the graph esges.
     */
    TSP(const std::string &nodes_filename, const std::string &edges_filename);

    /**
     * @brief Destructor for the TSP class.
     */
    ~TSP();

    /**
     * @brief Getter for the network graph.
     * @return A pointer to the network graph.
     */
    Graph<Node> *getNetworkGraph() const;

    /**
     * @brief Implementation of the TSP backtracking approach
     */
    void tspBacktracking(unsigned int dist[][14], int n, int currI, int curDist, unsigned int currentPath[], int& ans, unsigned int path[]) const;

private:
    Graph<Node> *network;
};

#endif // TSP_HPP
