#ifndef NODE_H
#define NODE_H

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
     * @param label The name of the node.
     */
    Node(const std::string &id, const std::string &label, const float &latitude, const float &longitude);

    /**
     * @brief Constructor to simple Toy-Graphs files.
     * @param id The id associated with the node.
     */
    Node(const std::string &id);

    // Methods for common attributes
    /**
     * @brief Get the id associated with the node.
     * @return The id associated with the node.
     */
    std::string getId() const;

    /**
     * @brief Get the label associated with the node.
     * @return The code associated with the node.
     */
    std::string getLabel() const;

    /**
     * @brief Get the latitude associated with the node.
     * @return The latitude associated with the node.
     */
    float getLatitude() const;

    /**
     * @brief Get the longitude associated with the node.
     * @return The longitude associated with the node.
     */
    float getLongitude() const;

    // Operators overload
    /**
     * @brief Overloaded equality operator.
     * @param other The other node to compare.
     * @return True if the nodes ids are equal, false otherwise.
     */
    bool operator==(const Node &other);

private:
    std::string id;   //**< The node id */
    std::string label;   //**< The node id */
    float latitude;
    float longitude;
};

#endif //NODE_H
