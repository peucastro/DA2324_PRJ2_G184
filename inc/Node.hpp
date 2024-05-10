#ifndef NODE_HPP
#define NODE_HPP

#include <string>

/**
 * @class Node
 * @brief Represents a node in a network.
 */
class Node
{
public:
    /** @brief Default constructor. */
    Node();

    /**
     * @brief
     * @param id The id of the node.
     * @param latitude The latitude of the node.
     * @param longitude The longitude of the node.
     */
    Node(const unsigned int &id, const double &latitude, const double &longitude);

    /**
     * @brief
     * @param id The id of the node.
     * @param label The name of the node.
     * @param latitude The latitude of the node.
     * @param longitude The longitude of the node.
     */
    Node(const unsigned int &id, const std::string &label, const double &latitude, const double &longitude);

    /**
     * @brief Constructor to find vertices.
     * @param id The id associated with the node.
     */
    Node(const unsigned int &id);

    // Methods for common attributes
    /**
     * @brief Get the id associated with the node.
     * @return The id associated with the node.
     */
    unsigned int getId() const;

    /**
     * @brief Get the label associated with the node.
     * @return The code associated with the node.
     */
    std::string getLabel() const;

    /**
     * @brief Get the latitude associated with the node.
     * @return The latitude associated with the node.
     */
    double getLatitude() const;

    /**
     * @brief Get the longitude associated with the node.
     * @return The longitude associated with the node.
     */
    double getLongitude() const;

    // Operators overload
    /**
     * @brief Overloaded equality operator.
     * @param other The other node to compare.
     * @return True if the nodes ids are equal, false otherwise.
     */
    bool operator==(const Node &other);

    /**
    * @brief Overloaded less than operator.
    * @param other The other node to compare.
    * @return True if the node id is less than the other one, false otherwise.
    */
    bool operator<(const Node &other) const;

private:
    unsigned int id;    //**< The node id */
    std::string label; //**< The node label */
    double latitude;   //**< The node latitude */
    double longitude;  //**< The node longitude */
};

#endif // NODE_HPP
