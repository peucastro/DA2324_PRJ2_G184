#include "../inc/Graph.hpp"
#include "../inc/Node.hpp"
#include "../inc/TSP.hpp"
#include "../inc/Menu.hpp"

int main()
{
    try
    {
        TSP tspNetwork("../data/Toy-Graphs/shipping.csv");
        Menu menu(tspNetwork);
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << '\n';
        return -1;
    }

    return 0;
}
