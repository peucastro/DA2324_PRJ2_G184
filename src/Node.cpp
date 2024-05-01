#include "../inc/Node.hpp"

Node::Node() {}

Node::Node(const std::string &id, const std::string &label, const float &latitude, const float &longitude): id(id), label (label), latitude(latitude), longitude(longitude) {}

Node::Node(const std::string &id) : id(id) {}

std::string Node::getId() const
{
    return id;
}

std::string Node::getLabel() const
{
    return label;
}

float Node::getLatitude() const
{
    return latitude;
}

float Node::getLongitude() const
{
    return longitude;
}

bool Node::operator==(const Node &other)
{
    return this->id == other.id;
}
