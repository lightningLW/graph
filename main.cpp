#include <iostream>
#include "graph.h"
#include "weightedGraph.h"

int main()
{
#if 1       //@无向无权图
    Graph gp(8);
    // gp.add_edge(0, 5);
    // gp.add_edge(0, 1);
    // gp.add_edge(0, 2);
    //
    // gp.add_edge(1, 0);
    // gp.add_edge(1, 2);
    //
    // gp.add_edge(2, 0);
    // gp.add_edge(2, 1);
    // gp.add_edge(2, 3);
    // gp.add_edge(2, 4);
    //
    // gp.add_edge(3, 2);
    // gp.add_edge(3, 4);
    // gp.add_edge(3, 5);
    //
    // gp.add_edge(4, 2);
    // gp.add_edge(4, 3);
    //
    // gp.add_edge(5, 3);
    // gp.add_edge(5, 0);

    gp.add_edge(0, 1);
    gp.add_edge(0, 5);
    gp.add_edge(5, 4);
    gp.add_edge(4, 2);
    gp.add_edge(2, 3);
    gp.add_edge(5, 1);

    if (gp.isCycle() == true)
    {
        std::cout << "有环" << std::endl;
    }

    if (gp.is_twoGraph() == true)
    {
        std::cout << "是 二分图!" << std::endl;
    }
    else
    {
        std::cout << "不是 二分图!" << std::endl;
    }

    // size_t cnt = gp.connectedGraph_cnt();

    // auto connectedVec = gp.connectedGraph();
    // for (auto elem_vec : connectedVec)
    // {
    //     for (auto elem : elem_vec)
    //     {
    //         std::cout << elem << " ";
    //     }
    //     std::cout << std::endl;
    // }


    // std::vector<int> path;
    // path = gp.path_BFS(2, 1);
    // for (auto it = path.rbegin(); it != path.rend(); ++it)
    // {
    //     if (it == path.rend()-1)
    //     {
    //         std::cout << *it;
    //     }
    //     else
    //     {
    //         std::cout << *it << "-->";
    //     }
    // }
#endif       //@无向无权图

#if 0  //@有向有权图
    WeighedGraph w_gp(10);
    w_gp.add_edge(0, 1, 0.1);
    w_gp.add_edge(1, 0, 1.0);
    w_gp.add_edge(0, 2, 0.2);
    w_gp.add_edge(3, 0, 3.0);
    w_gp.add_edge(0, 4, 0.4);
    w_gp.add_edge(1, 4, 1.4);
    w_gp.add_edge(2, 1, 2.1);

    w_gp.printGraph();
#endif  //!@有向有权图

    return 0;
}
