#include <iostream>
#include "graph.h"
#include "undirectedGraph.h"

int main()
{
#if 0       //@无向无权图

    UndirectedGraph graph(8);
    graph.addEdge(5, 4);
    graph.addEdge(5, 2);
    graph.addEdge(5, 3);
    graph.addEdge(4, 2);
    graph.addEdge(2, 6);
    graph.addEdge(3, 1);
    graph.addEdge(1, 6);
    graph.addEdge(0, 7);

    // std::vector<int> vec = graph.BFS(5);

    // for (int i = 0; i != graph.size(); ++i)
    // {
    //     std::cout << vec[i] << " ";
    // }

    // std::vector<int> vec(graph.size());
    // graph.removeEdge(5, 3);
    // graph.removeEdge(2, 6);
    // std::vector<std::vector<int>> connected = graph.getConntected();
    // for (auto elem : connected)
    // {
    //     for (auto vertex: elem)
    //     {
    //         std::cout << vertex << " ";
    //     }
    //     std::cout << std::endl;
    // }

    graph.removeEdge(3, 1);
    std::deque<int> que = graph.path_BFS(5, 1);
    for (auto it : que)
    {
        std::cout << it << " ";
    }

    graph.removeEdge(4, 2);
    if (graph.isTwoGraph() == true)
    {
        std::cout << "\n" << "二分图, YES!" << std::endl;
    }
    else
    {
        std::cout << "\n" << "二分图, No!" << std::endl;
    }
#endif       //@无向无权图

#if 1       //@有向图

#endif      //!@有向图

    return 0;
}
