// Original code by Gonçalo Leão (OBRIGADA QUERIDO <3)
// Updated by DA 2023/2024 Team

#ifndef DA_TP_CLASSES_GRAPH
#define DA_TP_CLASSES_GRAPH

#include <iostream>
#include <vector>
#include <queue>
#include <limits>
#include <algorithm>
#include <unordered_map>
#include <map>
#include "MutablePriority.hpp"

template <class T>
class Edge;

#define INF std::numeric_limits<double>::max()

/************************* Vertex  **************************/

template <class T>
class Vertex
{
public:
    Vertex(T in);

    bool operator<(Vertex<T> & vertex) const; // // required by MutablePriorityQueue
    T getInfo() const;
    std::vector<Edge<T> *> getAdj() const;
    bool isVisited() const;
    bool isProcessing() const;
    unsigned int getIndegree() const;
    double getDist() const;
    Edge<T> *getPath() const;
    std::vector<Edge<T> *> getIncoming() const;

    double getCurrentFlow() const;
    void setCurrentFlow(const double &cur);
    double getUsedDelivery() const;
    void setUsedDelivery(const double &used);
    void setInfo(T info);
    void setVisited(bool visited);
    void setProcesssing(bool processing);
    void setIndegree(unsigned int indegree);
    void setDist(double dist);
    void setPath(Edge<T> *path);
    Edge<T> *addEdge(Vertex<T> *dest, double w);
    bool removeEdge(T in);
    void removeOutgoingEdges();

    friend class MutablePriorityQueue<Vertex>;
protected:
    T info;                     // info node
    std::unordered_map<Vertex<T>*, Edge<T>*> adj;; // outgoing edges

    // auxiliary fields
    bool visited = false;    // used by DFS, BFS, Prim ...
    bool processing = false; // used by isDAG (in addition to the visited attribute)
    unsigned int indegree;   // used by topsort
    double dist = 0;
    double currentFlow = 0;
    double usedDelivery = 0;
    Edge<T> *path = nullptr;

    std::unordered_map<Vertex<T>*, Edge<T>*> incoming; // incoming edges

    int queueIndex = 0; 		// required by MutablePriorityQueue and UFDS

    void deleteEdge(Edge<T> *edge);
};

/********************** Edge  ****************************/

template <class T>
class Edge
{
public:
    Edge(Vertex<T> *orig, Vertex<T> *dest, double d);

    Vertex<T> *getDest() const;
    double getDistance() const;
    //double getHaversineDistance() const;
    bool isSelected() const;
    Vertex<T> *getOrig() const;
    Edge<T> *getReverse() const;
    double getFlow() const;

    void setDistance(double distance);
    //void setHaversineDistance(double haversine_distance);
    void setSelected(bool selected);
    void setReverse(Edge<T> *reverse);
    void setFlow(double flow);
    bool operator<(const Edge<T> &other) const;

protected:
    Vertex<T> *dest; // destination vertex
    double distance;   // edge weight, can also be used for capacity

    // auxiliary fields
    bool selected = false;

    // used for bidirectional edges
    Vertex<T> *orig;
    Edge<T> *reverse = nullptr;

    double flow; // for flow-related problems
};

/********************** Graph  ****************************/

template <class T>
class Graph
{
public:
    /*
     * Auxiliary function to find a vertex with a given the content.
     */
    Vertex<T> *findVertex(const T &in) const;
    /*
     *  Adds a vertex with a given content or info (in) to a graph (this).
     *  Returns true if successful, and false if a vertex with that content already exists.
     */
    bool addVertex(const T &in);
    bool removeVertex(const T &in);

    /*
     * Adds an edge to a graph (this), given the contents of the source and
     * destination vertices and the edge weight (w).
     * Returns true if successful, and false if the source or destination vertex does not exist.
     */
    bool addEdge(const T &sourc, const T &dest, double w);
    bool removeEdge(const T &source, const T &dest);
    bool addBidirectionalEdge(const T &sourc, const T &dest, double w);

    int getNumVertex() const;
    std::vector<Vertex<T> *> getVertexSet() const;

    std::vector<T> dfs() const;
    std::vector<T> dfs(const T &source) const;
    void dfsVisit(Vertex<T> *v, std::vector<T> &res) const;
    std::vector<T> bfs(const T &source) const;

    bool isDAG() const;
    bool dfsIsDAG(Vertex<T> *v) const;
    std::vector<T> topsort() const;

protected:
    std::map<T, Vertex<T> *> vertexMap; // vertex map

    /*
     * Finds the index of the vertex with a given content.
     */
    int findVertexIdx(const T &in) const;
};

/************************* Vertex  **************************/

template <class T>
Vertex<T>::Vertex(T in) : info(in) {}
/*
 * Auxiliary function to add an outgoing edge to a vertex (this),
 * with a given destination vertex (d) and edge weight (w).
 */
template <class T>
Edge<T> *Vertex<T>::addEdge(Vertex<T> *d, double w)
{
    auto newEdge = new Edge<T>(this, d, w);
    adj[d] = newEdge;

    if (incoming.find(d) == incoming.end()) {
        incoming[d] = newEdge;
    }

    return newEdge;
}

/*
 * Auxiliary function to remove an outgoing edge (with a given destination (d))
 * from a vertex (this).
 * Returns true if successful, and false if such edge does not exist.
 */
template <class T>
bool Vertex<T>::removeEdge(T in)
{
    auto it = adj.find(in);
    if (it != adj.end())
    {
        Edge<T> *edge = it->second;
        Vertex<T> *dest = edge->getDest();
        adj.erase(it);
        deleteEdge(edge);

        auto incoming_it = dest->incoming.find(this);
        if (incoming_it != dest->incoming.end()) {
            dest->incoming.erase(incoming_it);
        }

        return true;
    }
    return false;
}

/*
 * Auxiliary function to remove an outgoing edge of a vertex.
 */
template <class T>
void Vertex<T>::removeOutgoingEdges()
{

    for (auto it = adj.begin(); it != adj.end(); ++it)
    {
        Edge<T> *edge = it->second;
        deleteEdge(edge);
    }
    adj.clear();
}

template <class T>
bool Vertex<T>::operator<(Vertex<T> & vertex) const {
    return this->dist < vertex.dist;
}

template <class T>
T Vertex<T>::getInfo() const
{
    return this->info;
}
template <class T>
double Vertex<T>::getCurrentFlow() const
{
    return this->currentFlow;
}
template <class T>
void Vertex<T>::setCurrentFlow(const double &cur)
{
    this->currentFlow = cur;
}
template <class T>
double Vertex<T>::getUsedDelivery() const
{
    return this->usedDelivery;
}
template <class T>
void Vertex<T>::setUsedDelivery(const double &used)
{
    this->usedDelivery = used;
}
template <class T>
std::vector<Edge<T> *> Vertex<T>::getAdj() const
{
    std::vector<Edge<T> *> adjVector;
    for (auto it = adj.begin(); it != adj.end(); ++it)
    {
        adjVector.push_back(it->second);
    }
    return adjVector;
}

template <class T>
bool Vertex<T>::isVisited() const
{
    return this->visited;
}

template <class T>
bool Vertex<T>::isProcessing() const
{
    return this->processing;
}

template <class T>
unsigned int Vertex<T>::getIndegree() const
{
    return this->indegree;
}

template <class T>
double Vertex<T>::getDist() const
{
    return this->dist;
}

template <class T>
Edge<T> *Vertex<T>::getPath() const
{
    return this->path;
}

template <class T>
std::vector<Edge<T> *> Vertex<T>::getIncoming() const
{
    std::vector<Edge<T> *> incomingVector;
    for (auto it = incoming.begin(); it != incoming.end(); ++it)
    {
        incomingVector.push_back(it->second);
    }
    return incomingVector;
}

template <class T>
void Vertex<T>::setInfo(T in)
{
    this->info = in;
}

template <class T>
void Vertex<T>::setVisited(bool visited)
{
    this->visited = visited;
}

template <class T>
void Vertex<T>::setProcesssing(bool processing)
{
    this->processing = processing;
}

template <class T>
void Vertex<T>::setIndegree(unsigned int indegree)
{
    this->indegree = indegree;
}

template <class T>
void Vertex<T>::setDist(double dist)
{
    this->dist = dist;
}

template <class T>
void Vertex<T>::setPath(Edge<T> *path)
{
    this->path = path;
}

template <class T>
void Vertex<T>::deleteEdge(Edge<T> *edge)
{
    Vertex<T> *dest = edge->getDest();
    // Remove the corresponding edge from the incoming list
    auto it = dest->incoming.begin();
    while (it != dest->incoming.end())
    {
        if ((*it)->getOrig()->getInfo() == info)
        {
            it = dest->incoming.erase(it);
        }
        else
        {
            it++;
        }
    }
    delete edge;
}

/********************** Edge  ****************************/

template <class T>
Edge<T>::Edge(Vertex<T> *orig, Vertex<T> *dest, double d) : orig(orig), dest(dest), distance(d) {}

template <class T>
Vertex<T> *Edge<T>::getDest() const
{
    return this->dest;
}

template <class T>
double Edge<T>::getDistance() const
{
    return this->distance;
}
template <class T>
void Edge<T>::setDistance(double distance)
{
    this->distance = distance;
}

/* template <class T>
double Edge<T>::getHaversineDistance() const
{
    return this->distance;
}

template <class T>
void Edge<T>::setHaversineDistance(double distance)
{
    this->distance = distance;
} */

template <class T>
Vertex<T> *Edge<T>::getOrig() const
{
    return this->orig;
}

template <class T>
Edge<T> *Edge<T>::getReverse() const
{
    return this->reverse;
}

template <class T>
bool Edge<T>::isSelected() const
{
    return this->selected;
}

template <class T>
double Edge<T>::getFlow() const
{
    return flow;
}

template <class T>
void Edge<T>::setSelected(bool selected)
{
    this->selected = selected;
}

template <class T>
void Edge<T>::setReverse(Edge<T> *reverse)
{
    this->reverse = reverse;
}

template <class T>
void Edge<T>::setFlow(double flow)
{
    this->flow = flow;
}

template <class T>
bool Edge<T>::operator<(const Edge<T> &other) const
{
    return distance < other.distance;
}

/********************** Graph  ****************************/

template <class T>
int Graph<T>::getNumVertex() const
{
    return vertexMap.size();
}

template <class T>
std::vector<Vertex<T> *> Graph<T>::getVertexSet() const
{
    std::vector<Vertex<T> *> vertices;
    for (const auto &pair : vertexMap) {
        vertices.push_back(pair.second);
    }
    return vertices;
}

/*
 * Auxiliary function to find a vertex with a given content.
 */
template <class T>
Vertex<T> *Graph<T>::findVertex(const T &in) const
{
    auto it = vertexMap.find(in);
    if (it != vertexMap.end()) {
        return it->second;
    }
    return nullptr;
}

/*
 * Finds the index of the vertex with a given content.
 */
template <class T>
int Graph<T>::findVertexIdx(const T &in) const
{
    // not being used as we work with maps
    return -1;
}
/*
 *  Adds a vertex with a given content or info (in) to a graph (this).
 *  Returns true if successful, and false if a vertex with that content already exists.
 */
template <class T>
bool Graph<T>::addVertex(const T &in)
{
    if (findVertex(in) != nullptr)
        return false;
    vertexMap[in] = new Vertex<T>(in);
    return true;
}

/*
 *  Removes a vertex with a given content (in) from a graph (this), and
 *  all outgoing and incoming edges.
 *  Returns true if successful, and false if such vertex does not exist.
 */
template <class T>
bool Graph<T>::removeVertex(const T &in)
{
    auto it = vertexMap.find(in);
    if (it != vertexMap.end())
    {
        auto v = it->second;
        v->removeOutgoingEdges();
        for (auto &pair : vertexMap)
        {
            pair.second->removeEdge(in);
        }
        delete v;
        vertexMap.erase(it);
        return true;
    }
    return false;
}

/*
 * Adds an edge to a graph (this), given the contents of the source and
 * destination vertices and the edge weight (w).
 * Returns true if successful, and false if the source or destination vertex does not exist.
 */
template <class T>
bool Graph<T>::addEdge(const T &sourc, const T &dest, double w)
{
    auto v1 = findVertex(sourc);
    auto v2 = findVertex(dest);
    if (v1 == nullptr || v2 == nullptr)
        return false;
    v1->addEdge(v2, w);
    return true;
}

/*
 * Removes an edge from a graph (this).
 * The edge is identified by the source (sourc) and destination (dest) contents.
 * Returns true if successful, and false if such edge does not exist.
 */
template <class T>
bool Graph<T>::removeEdge(const T &sourc, const T &dest)
{
    Vertex<T> *srcVertex = findVertex(sourc);
    if (srcVertex == nullptr)
    {
        return false;
    }
    return srcVertex->removeEdge(dest);
}

template <class T>
bool Graph<T>::addBidirectionalEdge(const T &sourc, const T &dest, double w)
{
    auto v1 = findVertex(sourc);
    auto v2 = findVertex(dest);
    if (v1 == nullptr || v2 == nullptr)
        return false;
    auto e1 = v1->addEdge(v2, w);
    auto e2 = v2->addEdge(v1, w);
    e1->setReverse(e2);
    e2->setReverse(e1);
    return true;
}

/****************** DFS ********************/

/*
 * Performs a depth-first search (dfs) traversal in a graph (this).
 * Returns a vector with the contents of the vertices by dfs order.
 */
template <class T>
std::vector<T> Graph<T>::dfs() const
{
    std::vector<T> res;
    for (auto v : vertexMap)
        v->setVisited(false);
    for (auto v : vertexMap)
        if (!v->isVisited())
            dfsVisit(v, res);
    return res;
}

/*
 * Performs a depth-first search (dfs) in a graph (this) from the source node.
 * Returns a vector with the contents of the vertices by dfs order.
 */
template <class T>
std::vector<T> Graph<T>::dfs(const T &source) const
{
    std::vector<T> res;
    // Get the source vertex
    auto s = findVertex(source);
    if (s == nullptr)
    {
        return res;
    }
    // Set that no vertex has been visited yet
    for (auto v : vertexMap)
    {
        v.second->setVisited(false);
    }
    // Perform the actual DFS using recursion
    dfsVisit(s, res);

    return res;
}

/*
 * Auxiliary function that visits a vertex (v) and its adjacent, recursively.
 * Updates a parameter with the list of visited node contents.
 */
template <class T>
void Graph<T>::dfsVisit(Vertex<T> *v, std::vector<T> & res) const {
    v->setVisited(true);
    res.push_back(v->getInfo());
    for (auto & e : v->getAdj()) {
        auto w = e->getDest();
        if (!w->isVisited()) {
            dfsVisit(w, res);
        }
    }
}

/****************** BFS ********************/
/*
 * Performs a breadth-first search (bfs) in a graph (this), starting
 * from the vertex with the given source contents (source).
 * Returns a vector with the contents of the vertices by bfs order.
 */
template <class T>
std::vector<T> Graph<T>::bfs(const T &source) const
{
    std::vector<T> res;
    // Get the source vertex
    auto s = findVertex(source);
    if (s == nullptr)
    {
        return res;
    }

    // Set that no vertex has been visited yet
    for (auto v : vertexMap)
    {
        v->setVisited(false);
    }

    // Perform the actual BFS using a queue
    std::queue<Vertex<T> *> q;
    q.push(s);
    s->setVisited(true);
    while (!q.empty())
    {
        auto v = q.front();
        q.pop();
        res.push_back(v->getInfo());
        for (auto &e : v->getAdj())
        {
            auto w = e->getDest();
            if (!w->isVisited())
            {
                q.push(w);
                w->setVisited(true);
            }
        }
    }
    return res;
}

/****************** isDAG  ********************/
/*
 * Performs a depth-first search in a graph (this), to determine if the graph
 * is acyclic (acyclic directed graph or DAG).
 * During the search, a cycle is found if an edge connects to a vertex
 * that is being processed in the stack of recursive calls (see theoretical classes).
 * Returns true if the graph is acyclic, and false otherwise.
 */

template <class T>
bool Graph<T>::isDAG() const
{
    for (auto v : vertexMap)
    {
        v->setVisited(false);
        v->setProcesssing(false);
    }
    for (auto v : vertexMap)
    {
        if (!v->isVisited())
        {
            if (!dfsIsDAG(v))
                return false;
        }
    }
    return true;
}

/**
 * Auxiliary function that visits a vertex (v) and its adjacent, recursively.
 * Returns false (not acyclic) if an edge to a vertex in the stack is found.
 */
template <class T>
bool Graph<T>::dfsIsDAG(Vertex<T> *v) const
{
    v->setVisited(true);
    v->setProcesssing(true);
    for (auto e : v->getAdj())
    {
        auto w = e->getDest();
        if (w->isProcessing())
            return false;
        if (!w->isVisited())
        {
            if (!dfsIsDAG(w))
                return false;
        }
    }
    v->setProcesssing(false);
    return true;
}

/****************** toposort ********************/
/*
 * Performs a topological sorting of the vertices of a graph (this).
 * Returns a vector with the contents of the vertices by topological order.
 * If the graph has cycles, returns an empty vector.
 * Follows the algorithm described in theoretical classes.
 */

template <class T>
std::vector<T> Graph<T>::topsort() const
{
    std::vector<T> res;

    for (auto v : vertexMap)
    {
        v->setIndegree(0);
    }
    for (auto v : vertexMap)
    {
        for (auto e : v->getAdj())
        {
            unsigned int indegree = e->getDest()->getIndegree();
            e->getDest()->setIndegree(indegree + 1);
        }
    }

    std::queue<Vertex<T> *> q;
    for (auto v : vertexMap)
    {
        if (v->getIndegree() == 0)
        {
            q.push(v);
        }
    }

    while (!q.empty())
    {
        Vertex<T> *v = q.front();
        q.pop();
        res.push_back(v->getInfo());
        for (auto e : v->getAdj())
        {
            auto w = e->getDest();
            w->setIndegree(w->getIndegree() - 1);
            if (w->getIndegree() == 0)
            {
                q.push(w);
            }
        }
    }

    if (res.size() != vertexMap.size())
    {
        // std::cout << "Impossible topological ordering!" << std::endl;
        res.clear();
        return res;
    }

    return res;
}

#endif /* DA_TP_CLASSES_GRAPH */
