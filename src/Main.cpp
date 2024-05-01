#include "../inc/Graph.hpp"
#include "../inc/Node.hpp"
#include "../inc/TSP.hpp"

int main()
{
    try
    {
        TSP tsp("../data/Toy-Graphs/shipping.csv");
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << '\n';
        return -1;
    }

    return 0;
}
