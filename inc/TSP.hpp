#ifndef TSP_H
#define TSP_H

#include <fstream>
#include <sstream>
#include <filesystem>

#include "Graph.hpp"
#include "Node.hpp"

/**
 * @brief Class representing a water supply network.
 *
 * This class provides functionality to model and analyze a water supply network, including methods
 * for calculating maximum flow, evaluating network metrics, and managing network components.
 */
class TSP
{
public:
    /**
     * @brief Default constructor for the WaterNetwork class.
     */
    TSP();

    /**
     * @brief Constructor for the TSP class.
     * This constructor initializes a tsp network graph by parsing data from provided files.
     *
     * @param graph_filename The filename of the CSV file containing our graph data.
     */
    TSP(const std::string graph_filename);

    /**
     * @brief Constructor for the TSP class.
     * This constructor initializes a tsp network graph by parsing data from provided files.
     *
     * @param nodes_filename The filename of the CSV file containing the graph nodes.
     * @param edges_filename The filename of the CSV file containing the graph esges.
     */
    TSP(const std::string nodes_filename, const std::string edges_filename);

    /**
     * @brief Destructor for the WaterNetwork class.
     */
    ~TSP();

    /**
     * @brief Getter for the network graph.
     * @return A pointer to the network graph.
     */
    Graph<Node> *getNetworkGraph() const;

private:
    Graph<Node> *network;
};

#endif // TSP_H
