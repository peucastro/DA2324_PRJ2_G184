#include "../inc/Node.hpp"

Node::Node() {}

Node::Node(const std::string &id, const double &latitude, const double &longitude) : id(id), latitude(latitude), longitude(longitude) { label = "NO_LABEL"; }

Node::Node(const std::string &id, const std::string &label, const double &latitude, const double &longitude) : id(id), label(label), latitude(latitude), longitude(longitude) {}

Node::Node(const std::string &id) : id(id) {}

std::string Node::getId() const
{
    return id;
}

std::string Node::getLabel() const
{
    return label;
}

double Node::getLatitude() const
{
    return latitude;
}

double Node::getLongitude() const
{
    return longitude;
}

bool Node::operator==(const Node &other)
{
    return this->id == other.id;
}
