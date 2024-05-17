#include "../inc/TSP.hpp"
using namespace std;

TSP::TSP() {}

TSP::TSP(const string &graph_filename)
{
    network = new Graph<Node>();

    ifstream graph_file(graph_filename);
    if (!graph_file.is_open())
        throw runtime_error("Graph file does not exist!");

    string line;

    // Skip header line
    getline(graph_file, line);

    // Temporary storage for node values
    string origin_str, dest_str, dist_str;
    unsigned int origin, dest;
    double dist;

    // Parse edges line by line
    while (getline(graph_file, line))
    {
        istringstream iss(line);
        getline(iss, origin_str, ',');
        getline(iss, dest_str, ',');
        getline(iss, dist_str, '\r');

        origin = stoi(origin_str);
        dest = stoi(dest_str);
        dist = stod(dist_str);

        network->addVertex(Node(origin));
        network->addVertex(Node(dest));

        Vertex<Node> *v1 = network->findVertex(Node(origin));
        Vertex<Node> *v2 = network->findVertex(Node(dest));

        Edge<Node> edge_temp(v1, v2, dist);
        Edge<Node> edge_temp_(v2, v1, dist);
        edges.insert(edge_temp);
        edges.insert(edge_temp_);
        network->addEdge(Node(origin), Node(dest), dist);
        network->addEdge(Node(dest), Node(origin), dist);
    }
    graph_file.close();
}

TSP::TSP(const string &nodes_filename, const string &edges_filename)
{
    network = new Graph<Node>();

    ifstream nodes_file(nodes_filename);
    if (!nodes_file.is_open())
        throw runtime_error("Nodes file does not exist!");

    ifstream edges_file(edges_filename);
    if (!edges_file.is_open())
        throw runtime_error("Edges file does not exist!");

    // Skip header lines
    string line;
    getline(nodes_file, line);
    getline(edges_file, line);

    // Temporary storage for node and edge values
    string id_str, lon_str, lat_str, origin_str, dest_str, dist_str;
    unsigned int id, origin, dest;
    double dist, lon, lat;

    // Parse nodes
    while (getline(nodes_file, line))
    {
        istringstream iss(line);
        getline(iss, id_str, ',');
        getline(iss, lon_str, ',');
        getline(iss, lat_str, '\r');

        id = stoi(id_str);
        lon = stod(lon_str);
        lat = stod(lat_str);

        network->addVertex(Node(id, lon, lat));
    }

    // Parse edges
    while (getline(edges_file, line))
    {
        istringstream iss(line);
        getline(iss, origin_str, ',');
        getline(iss, dest_str, ',');
        getline(iss, dist_str, '\r');

        origin = stoi(origin_str);
        dest = stoi(dest_str);
        dist = stod(dist_str);

        network->addEdge(Node(origin), Node(dest), dist);
        network->addEdge(Node(dest), Node(origin), dist);

        Vertex<Node> *v1 = network->findVertex(Node(origin));
        Vertex<Node> *v2 = network->findVertex(Node(dest));

        Edge<Node> edge_temp(v1, v2, dist);
        Edge<Node> edge_temp_(v2, v1, dist);
        edges.insert(edge_temp);
        edges.insert(edge_temp_);
    }

    nodes_file.close();
    edges_file.close();
}

TSP::TSP(const string &nodes_filename, const string &edges_filename, const unsigned int &n)
{
    network = new Graph<Node>();
    unsigned int nodes_count = n;

    ifstream nodes_file(nodes_filename);
    if (!nodes_file.is_open())
        throw runtime_error("Nodes file does not exist!");

    ifstream edges_file(edges_filename);
    if (!edges_file.is_open())
        throw runtime_error("Edges file does not exist!");

    // Skip header lines
    string line;
    getline(nodes_file, line);
    getline(edges_file, line);

    // Temporary storage for node and edge values
    string id_str, lon_str, lat_str, origin_str, dest_str, dist_str;
    unsigned int id, origin, dest;
    double dist, lon, lat;

    // Parse nodes
    while (getline(nodes_file, line) && nodes_count > 0)
    {
        istringstream iss(line);
        getline(iss, id_str, ',');
        getline(iss, lon_str, ',');
        getline(iss, lat_str, '\r');

        id = stoi(id_str);
        lon = stod(lon_str);
        lat = stod(lat_str);

        network->addVertex(Node(id, lon, lat));
        --nodes_count;
    }

    // Parse edges
    while (getline(edges_file, line))
    {
        istringstream iss(line);
        getline(iss, origin_str, ',');
        getline(iss, dest_str, ',');
        getline(iss, dist_str, '\r');

        origin = stoi(origin_str);
        dest = stoi(dest_str);
        dist = stod(dist_str);

        network->addEdge(Node(origin), Node(dest), dist);
        network->addEdge(Node(dest), Node(origin), dist);
    }

    nodes_file.close();
    edges_file.close();
}

TSP::~TSP()
{
    delete network;
}

Graph<Node> *TSP::getNetworkGraph() const
{
    return network;
}

double TSP::backtracking(vector<vector<double>> dists, unsigned int n, vector<unsigned int> &path)
{
    vector<unsigned int> currPath(n);
    double minDist = INF;
    currPath[0] = 0;

    tspRec(dists, n, 1, 0, currPath, minDist, path);

    return minDist;
}

double TSP::t_Approximation(std::vector<std::vector<double>> dists, unsigned int n, std::vector<unsigned int> &path)
{
    path.clear();
    double minDist = 0.0;

    Graph<Node> *mst = prim(network);

    vector<Node> preOrder = mst->dfs(Node(0));
    preOrder.push_back(Node(0));

    auto it = preOrder.begin();
    for (it; it != preOrder.end() - 1; ++it)
    {
        path.push_back(it->getId());
        double dist = INF;
        Vertex<Node> *orig = network->findVertex(*it);
        Vertex<Node> *dest = network->findVertex(*(it + 1));

        for (Edge<Node> *e : orig->getAdj())
        {
            if (e->getDest() == dest)
            {
                dist = e->getDistance();
                break;
            }
        }

        if (dist != INF)
            minDist += dist;
        else
            minDist += haversineDistance(orig->getInfo().getLatitude(), orig->getInfo().getLongitude(), dest->getInfo().getLatitude(), dest->getInfo().getLongitude());
    }

    return minDist;
}
double TSP::tsp_greedy(std::vector<std::vector<double>> dists, unsigned int n, std::vector<unsigned int> &path)
{
    double sum = 0;
    std::map<int, int> visitedRouteList;
    std::vector<int> currPath;
    int i = 0;

    visitedRouteList[0] = 1;

    currPath.push_back(0);

    while (currPath.size() < n)
    {
        double j = -1;
        double min = INF;

        for (int k = 0; k < n; ++k)
        {
            if (k != i && visitedRouteList[k] == 0 && dists[i][k] < min)
            {
                min = dists[i][k];
                j = k;
            }
        }

        if (j == -1)
        {
            for (int k = 0; k < n; ++k)
            {
                if (visitedRouteList[k] == 0 && dists[i][k] < min)
                {
                    min = dists[i][k];
                    j = k;
                }
            }
        }

        double currDist;
        if (min == INF)
        {
            for (int k = 0; k < n; ++k)
            {
                currDist = INF;
                if (visitedRouteList[k] == 0)
                {
                    Vertex<Node> *src = network->findVertex(Node(i));
                    Vertex<Node> *dest = network->findVertex(Node(k));

                    currDist = haversineDistance(src->getInfo().getLatitude(), src->getInfo().getLatitude(), dest->getInfo().getLatitude(), dest->getInfo().getLatitude());

                    if (currDist < min)
                    {
                        min = currDist;
                        j = k;
                    }
                }
            }
        }

        if (min == INF)
        {
            throw runtime_error("NO SUITABLE TOUR FOUND!");
            return -1;
        }

        currPath.push_back(j);
        sum += min;
        visitedRouteList[j] = 1;
        i = j;
    }

    currPath.push_back(0);
    if (dists[i][0] < INF)
        sum += dists[i][0];
    else
    {
        Vertex<Node> *src = network->findVertex(Node(i));
        Vertex<Node> *dest = network->findVertex(Node(0));

        sum += haversineDistance(src->getInfo().getLatitude(), src->getInfo().getLatitude(), dest->getInfo().getLatitude(), dest->getInfo().getLatitude());
    }

    path.clear();
    for (int vertex : currPath)
    {
        path.push_back(vertex);
    }

    return sum;
}

bool TSP::recursive_visit(int start_node, int n, std::vector<std::vector<double>> edgeVisit, std::map<int, bool> visitedRouteList, std::vector<std::vector<double>> dists, Vertex<Node> *cur_node, stack <unsigned int>& rote){

    int stack_size = rote.size();

    std::stack<unsigned int> copy = rote;

    /*
    cout << copy.size() << " ";
    while(!copy.empty()){
        cout << copy.top() << "-> ";
        copy.pop();
    }
    cout << endl;*/

    //caso base
    if(stack_size == n){
        //cout << "uepa" << endl;
        //check if connects to zero
        for(auto edge : cur_node->getAdj()) {
            if (edge->getDest()->getInfo().getId() == start_node) {
                rote.push(start_node);
                return true;
            }
        }
    }

    int node_id = cur_node->getInfo().getId();
    visitedRouteList[node_id] = true;

    //cout << "Let's try " << node_id << endl;

    int nearest_node = -1;
    double nearest_distance = INF;

    for(auto edge : cur_node->getAdj()) {
        int neighbor_id = edge->getDest()->getInfo().getId();

        //if the path is available
        if (!visitedRouteList[neighbor_id]){
            //and the neighbor is not yet visited
            //cout << "vizinho nn visitado: " << neighbor_id << endl;
            if(!edgeVisit[node_id][neighbor_id]) {

                //cout << "vizinho bom: " << neighbor_id << endl;
                double distance = dists[node_id][neighbor_id];
                if (distance < nearest_distance) {
                    nearest_distance = distance;
                    nearest_node = neighbor_id;
                }
            }
        }
    }

    if(nearest_node != -1) {
        //cout << node_id << " to " << nearest_node << endl;
        edgeVisit[node_id][nearest_node] = 1;
        rote.push(nearest_node);
        Vertex<Node> *near_node = network->findVertex(nearest_node);

        if (recursive_visit(start_node ,n, edgeVisit, visitedRouteList, dists, near_node, rote)) {
            return true;
        } else {
            //std::cout << "ops nn deu" << std::endl;
            rote.pop();
            visitedRouteList[node_id] = false;
            //cout << "marcamos: " << nearest_node<< " como nn visitado" << endl;
            if(recursive_visit(start_node, n, edgeVisit, visitedRouteList, dists, cur_node, rote))
                return true;
        }
    }

    return false;
}

double TSP::tsp_incomplete(std::vector<std::vector<double>> dists, unsigned int n, std::vector<unsigned int> &path){

    double total_distance = 0;
    std::vector<std::vector<double>> edgeVisit(n, vector<double>(n, 0));
    std::map<int, bool> visitedRouteList;
    std::stack <unsigned int> rote;

    unsigned int start_node = 0;

    unsigned int current_node = start_node;
    rote.push(start_node);

    Vertex<Node> *cur_node = network->findVertex(current_node);

    if (!recursive_visit(start_node, n, edgeVisit, visitedRouteList, dists, cur_node, rote)){
        cout << "No viable path is available";
        return -1;
    }

    int counter = 0;
    while(!rote.empty()){
        path[counter] = rote.top();
        counter++;
        cout << rote.top() << "-> ";
        rote.pop();
    }
    cout << endl;

    for(int i = 0; i < path.size(); ++i){
        cout << path[i] << " ";
        total_distance += dists[i][i+1];
    }

    cout << total_distance;
    return total_distance;
}
