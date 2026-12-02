#include <iostream>
#include "graph.h"


int main()
{
    Graph gp(5);
    gp.add_edge(0, 1);
    gp.add_edge(0, 2);
    gp.add_edge(0, 3);
    gp.add_edge(0, 4);

    gp.add_edge(1, 2);
    gp.add_edge(1, 4);

    gp.print_graph();

    return 0;
}
