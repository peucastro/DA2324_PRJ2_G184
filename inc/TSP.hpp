#ifndef TSP_HPP
#define TSP_HPP

#include "Graph.hpp"
#include "Node.hpp"
#include "Utils.hpp"
#include <fstream>
#include <sstream>
#include <filesystem>
#include <climits>
#include <set>
#include <stack>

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
     * @brief Constructor for the TSP class.
     * This constructor initializes a tsp network graph by parsing data from provided files.
     *
     * @param nodes_filename The filename of the CSV file containing the graph nodes.
     * @param edges_filename The filename of the CSV file containing the graph esges.
     * @param n The amount of nodes to be parsed.
     */
    TSP(const std::string &nodes_filename, const std::string &edges_filename, const unsigned int &n);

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
     * @brief TSP backtracking.
     */
    double backtracking(std::vector<std::vector<double>> dists, unsigned int n, std::vector<unsigned int> &path);
    double t_Approximation(std::vector<std::vector<double>> dists, unsigned int n, std::vector<unsigned int> &path);
    double tsp_greedy(std::vector<std::vector<double>> dists, unsigned int n, std::vector<unsigned int> &path);
    double tsp_incomplete(std::vector<std::vector<double>> dists, unsigned int n, std::vector<unsigned int> &path);
    bool recursive_visit(int start_node, int n, std::vector<std::vector<double>> edgeVisit, std::map<int, bool> visitedRouteList, std::vector<std::vector<double>> dists, Vertex<Node> *cur_node, std::stack <unsigned int>& rote);

private:
    Graph<Node> *network;
    std::set<Edge<Node>> edges;
};

#endif // TSP_HPP
