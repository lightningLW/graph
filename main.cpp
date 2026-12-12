#include <iostream>
#include "graph.h"
#include "weightedGraph.h"
#include "undirectedGraph.h"

int main()
{
#if 1       //@无向无权图

    UndirectedGraph graph(8);
    graph.addEdge(5, 4);
    graph.addEdge(5, 2);
    graph.addEdge(5, 3);
    graph.addEdge(4, 2);
    graph.addEdge(2, 6);
    graph.addEdge(3, 1);
    graph.addEdge(1, 6);
    graph.addEdge(0, 7);

    std::vector<int> vec(graph.size());
#endif       //@无向无权图

    return 0;
}
