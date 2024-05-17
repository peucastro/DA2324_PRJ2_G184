#include <math.h>
#include <limits.h>
#include "Node.hpp"
#include "Graph.hpp"
#include "MutablePriority.hpp"

/**
 * @brief Creates an adjacency matrix for a given graph.
 *
 * This function constructs an adjacency matrix representation of the input graph. The adjacency matrix
 * is a 2D vector where the element at position (i, j) represents the distance from node i to node j.
 * If there is no direct edge between node i and node j, the distance is set to infinity (INF).
 *
 * Steps:
 * 1. Initialize a 2D vector `adjMatrix` with dimensions equal to the number of vertices in the graph.
 *    Set all elements to infinity (INF) to indicate no direct edges initially.
 * 2. Iterate through all vertices in the graph.
 * 3. For each vertex, iterate through its adjacent edges.
 * 4. For each edge, update the corresponding element in the adjacency matrix with the edge's distance.
 * 5. Return the populated adjacency matrix.
 *
 * @param g A pointer to the graph object. The graph is assumed to have methods `getNumVertex`, `getVertexSet`,
 *          and the vertex and edge classes are assumed to have methods `getAdj`, `getInfo`, `getId`, `getDest`, and `getDistance`.
 * @return A 2D vector representing the adjacency matrix of the graph. `adjMatrix[i][j]` will contain the distance from node i to node j.
 *
 * @note The time complexity of this function is O(V + E), where V is the number of vertices and E is the number of edges in the graph.
 *       This is because each vertex and each edge is visited exactly once during the construction of the adjacency matrix.
 */
std::vector<std::vector<double>> createAdjacencyMatrix(const Graph<Node> *g);

/**
 * @brief Recursive helper function for the TSP backtracking algorithm.
 *
 * This function explores all possible paths recursively and updates the minimum distance
 * and path if a shorter path is found. The function ensures that each node is visited exactly once.
 *
 * Steps:
 * 1. If all nodes have been visited (base case), complete the tour by adding the distance from the last node to the starting node.
 * 2. Check if the completed tour's distance is less than the current minimum distance and update if necessary.
 * 3. If not all nodes have been visited, iterate through all nodes to explore possible paths.
 * 4. For each node, check if adding this node to the current path does not exceed the current minimum distance.
 * 5. Ensure the node has not been visited in the current path by checking the current path up to the current index.
 * 6. If the node is valid, add it to the current path and recursively explore further paths.
 * 7. Backtrack by removing the node from the current path and trying the next possibility.
 *
 * @param dists A 2D vector containing the distances between nodes. `dists[i][j]` represents the distance from node `i` to node `j`.
 * @param n The total number of nodes in the graph.
 * @param curI The current index in the path being explored.
 * @param curDist The current total distance of the path being explored.
 * @param curPath The current path being explored, represented as a vector of node indices.
 * @param minDist A reference to the minimum distance found so far.
 * @param path A reference to the vector storing the optimal path.
 *
 * @note The time complexity of this function is O(n!), where n is the number of nodes. This complexity arises
 * from the need to evaluate all possible permutations of nodes to find the optimal path.
 */
void tspRec(std::vector<std::vector<double>> dists, unsigned int n, unsigned int curI, double curDist, std::vector<unsigned int> curPath,
            double &minDist, std::vector<unsigned int> &path);

/**
 * @brief Calculates the Haversine distance between two geographical points.
 *
 * This function computes the Haversine distance, which is the shortest distance over the earth's surface
 * between two points specified by their latitude and longitude. The formula accounts for the spherical shape of the Earth.
 *
 * Steps:
 * 1. Convert the latitude and longitude values from degrees to radians.
 * 2. Compute the differences in latitude and longitude.
 * 3. Apply the Haversine formula to calculate the distance.
 * 4. Return the distance in kilometers.
 *
 * @param lat1 Latitude of the first point in degrees.
 * @param lon1 Longitude of the first point in degrees.
 * @param lat2 Latitude of the second point in degrees.
 * @param lon2 Longitude of the second point in degrees.
 * @return The Haversine distance between the two points in kilometers.
 *
 * @note The time complexity of this function is O(1) since the calculations involve a constant number of mathematical operations.
 */
double haversineDistance(double lat1, double lon1, double lat2, double lon2);

/**
 * @brief Computes the Minimum Spanning Tree (MST) of a graph using Prim's algorithm.
 *
 * This function implements Prim's algorithm to find the MST of the input graph. The MST is a subset
 * of the graph that connects all the vertices together, without any cycles, and with the minimum possible total edge weight.
 *
 * Steps:
 * 1. Check if the input graph is empty. If it is, return nullptr.
 * 2. Initialize a new graph to store the MST.
 * 3. Set the distance of all vertices in the graph to infinity (INF), set their path to nullptr, and mark them as not visited.
 * 4. Select an arbitrary starting vertex and set its distance to 0.
 * 5. Insert the starting vertex into a mutable priority queue.
 * 6. While the priority queue is not empty:
 *    - Extract the vertex with the minimum distance from the priority queue.
 *    - Mark this vertex as visited and add it to the MST.
 *    - For each adjacent edge of this vertex, if the destination vertex is not visited and the edge weight is less than the current distance of the destination vertex:
 *      - Update the path and distance of the destination vertex.
 *      - Insert the destination vertex into the priority queue.
 * 7. After all vertices have been processed, add the edges to the MST based on the path information stored in each vertex.
 * 8. Return the graph representing the MST.
 *
 * @param g A pointer to the input graph for which the MST is to be computed.
 * @return A pointer to the graph representing the MST, or nullptr if the input graph is empty.
 *
 * @note The time complexity of this function is O((V + E) log V), where V is the number of vertices and E is the number of edges.
 *       This complexity arises from the operations of inserting and extracting vertices from the priority queue.
 */
Graph<Node> *prim(Graph<Node> *g);
