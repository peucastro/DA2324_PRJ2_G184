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

/**
 * @class TSP
 * @brief The set of functions developed in this project.
*/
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
     *
     * @note The complexity of this function is O(E), where E is the number of lines in the graph file.
     */
    TSP(const std::string &graph_filename);

    /**
     * @brief Constructor for the TSP class.
     * This constructor initializes a tsp network graph by parsing data from provided files.
     *
     * @param nodes_filename The filename of the CSV file containing the graph nodes.
     * @param edges_filename The filename of the CSV file containing the graph esges.
     *
     * @note The complexity of this function is O(V + E), where V is the number of lines in the nodes file
     * and E is the number of lines in the edges file.
     */
    TSP(const std::string &nodes_filename, const std::string &edges_filename);

    /**
     * @brief Constructor for the TSP class.
     * This constructor initializes a tsp network graph by parsing data from provided files.
     *
     * @param nodes_filename The filename of the CSV file containing the graph nodes.
     * @param edges_filename The filename of the CSV file containing the graph esges.
     * @param n The amount of nodes to be parsed.
     *
     * @note The complexity of this function is O(N + E), where N is the amount of nodes to be parsed and E is the number of lines in the edges file.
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
     * @brief Solves the Traveling Salesman Problem (TSP) using a backtracking algorithm.
     *
     * This function calculates the minimum distance required to visit all nodes in a graph,
     * starting and ending at the node labeled with the zero-identifier label. The algorithm
     * employs a recursive backtracking approach to explore all possible tours and selects
     * the one with the minimum distance.
     *
     * Steps:
     * 1. Initialize the current path with the starting node (0).
     * 2. Set the initial minimum distance to infinity.
     * 3. Call the recursive function `tspRec` to explore all possible paths.
     * 4. Return the minimum distance found by the recursive exploration.
     *
     * @param dists A 2D vector containing the distances between nodes. `dists[i][j]` represents the distance from node `i` to node `j`.
     * @param n The total number of nodes in the graph.
     * @param path A reference to a vector that will store the optimal path found. The path will start and end at node 0.
     * @return The minimum distance of the optimal tour.
     *
     * @note The time complexity of this function is O(n!), where n is the number of nodes. This is due to the nature of the
     * backtracking approach, which explores all possible permutations of the nodes.
     */
    double backtracking(std::vector<std::vector<double>> dists, unsigned int n, std::vector<unsigned int> &path);

    /**
     * @brief Implements a 2-approximation algorithm for the Traveling Salesman Problem (TSP) using the triangular inequality.
     *
     * This function approximates the solution to the TSP using a Minimum Spanning Tree (MST) and a depth-first search (DFS) traversal
     * to achieve a tour that respects the triangular inequality, ensuring a 2-approximation of the optimal solution. The tour starts
     * and ends at the node with the zero-identifier label.
     *
     * Steps:
     * 1. Clear the current path.
     * 2. Initialize the total minimum distance to 0.
     * 3. Compute the MST of the input graph using Prim's algorithm.
     * 4. Perform a pre-order DFS traversal on the MST starting from the node with the zero-identifier label.
     * 5. Add the starting node to the end of the DFS traversal to complete the tour.
     * 6. Iterate through the pre-order traversal:
     *    - For each node in the traversal, find the corresponding vertex in the original graph.
     *    - Find the distance to the next node in the traversal. If a direct edge exists, use its distance.
     *    - If no direct edge exists, compute the Haversine distance between the nodes.
     *    - Add the distance to the total minimum distance.
     *    - Add the current node's identifier to the path.
     * 7. Return the total minimum distance of the approximated tour.
     *
     * @param dists A 2D vector containing the distances between nodes. `dists[i][j]` represents the distance from node `i` to node `j`.
     * @param n The total number of nodes in the graph.
     * @param path A reference to a vector that will store the approximated path. The path will start and end at node 0.
     * @return The total minimum distance of the approximated TSP tour.
     *
     * @note The time complexity of this function is O(V + E), where V is the number of vertices and E is the number of edges.
     *       This is due to the combination of Prim's algorithm and the DFS traversal.
     */
    double t_Approximation(std::vector<std::vector<double>> dists, unsigned int n, std::vector<unsigned int> &path);

    /**
     * @brief Implements a greedy heuristic algorithm for the Traveling Salesman Problem (TSP).
     *
     * This function uses a greedy approach to solve the TSP, starting and ending the tour at the node with the zero-identifier label.
     * The emphasis is on efficiency, making it feasible even for large graphs. The algorithm repeatedly selects the nearest unvisited
     * node until all nodes are visited, forming a tour.
     *
     * Steps:
     * 1. Initialize the total distance sum to 0.
     * 2. Mark the starting node (node 0) as visited and add it to the current path.
     * 3. While the current path does not include all nodes:
     *    - Find the nearest unvisited node from the current node.
     *    - If a direct edge exists, use its distance. Otherwise, compute the Haversine distance.
     *    - Update the total distance sum.
     *    - Mark the nearest unvisited node as visited and add it to the current path.
     *    - Move to the nearest unvisited node.
     * 4. After all nodes are visited, return to the starting node (node 0).
     * 5. Update the total distance sum with the distance from the last visited node back to node 0.
     * 6. Clear the input path and populate it with the nodes in the order they were visited.
     * 7. Return the total distance of the tour.
     *
     * @param dists A 2D vector containing the distances between nodes. `dists[i][j]` represents the distance from node `i` to node `j`.
     * @param n The total number of nodes in the graph.
     * @param path A reference to a vector that will store the greedy approximated path. The path will start and end at node 0.
     * @return The total distance of the approximated TSP tour using the greedy heuristic.
     *
     * @note The time complexity of this function is O(n^2 * log2(2)), where n is the number of nodes. This arises because for each node, the algorithm checks all other nodes to find the nearest unvisited node.
     */
    double tsp_greedy(std::vector<std::vector<double>> dists, unsigned int n, std::vector<unsigned int> &path);

    /**
     * @brief Approximates the solution to the Traveling Salesman Problem (TSP) for graphs that are not fully connected.
     *
     * This function implements a heuristic approach to solve the TSP even in graphs that are not guaranteed to be fully connected.
     * The algorithm ensures that it provides a solution starting from a given source node by ignoring the nodes that
     * prevent the tour from returning to the origin Node.
     *
     * Steps:
     * 1. Initialize the total distance sum to 0 and set the starting node (source) as visited.
     * 2. Add the starting node to the current path.
     * 3. While not all nodes have been visited:
     *    - Find the nearest unvisited node from the current node.
     *    - If no direct edge exists, compute the Haversine distance.
     *    - Update the total distance sum.
     *    - Mark the nearest unvisited node as visited and add it to the current path.
     *    - Move to the nearest unvisited node.
     * 4. If the last visited node cannot directly return to the starting node, backtrack until a node that can is found.
     * 5. Update the total distance sum with the distance from the last visited node back to the starting node.
     * 6. Clear the input path and populate it with the nodes in the order they were visited.
     * 7. Return the total distance of the approximated TSP tour.
     *
     * @param src A pointer to the starting Vertex<Node>.
     * @param dists A 2D vector containing the distances between nodes. `dists[i][j]` represents the distance from node `i` to node `j`.
     * @param n The total number of nodes in the graph.
     * @param path A reference to a vector that will store the approximated path. The path will start and end at the source node.
     * @return The total distance of the approximated TSP tour. If no valid tour is found, it returns the distance of the incomplete tour.
     *
     * @note The time complexity of this function is O(n^2 * log2(n)), where n is the number of nodes. This arises because for each node, the algorithm checks all other nodes to find the nearest unvisited node.
     */
    double tsp_incomplete(Vertex<Node> *src, std::vector<std::vector<double>> dists, unsigned int n, std::vector<unsigned int> &path);

private:
    Graph<Node> *network; //**< The network Graph */
};

#endif // TSP_HPP
