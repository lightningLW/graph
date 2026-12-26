#include <iostream>
#include "graph.h"
#include "undirectedGraph.h"
#include "diGraph.h"
#include "edgeWeightedGraph.h"
#include <queue>
#include "EdgeWeightedDiGraph.h"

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

#if 0       //@有向图

    //参考书的371 图4.2.7
    // DiGraph gp(13);
    // gp.addEdge(0, 5);
    // gp.addEdge(0, 1);
    // gp.addEdge(0, 6);
    // gp.addEdge(5, 4);
    // gp.addEdge(6, 4);
    // gp.addEdge(6, 9);
    // gp.addEdge(9, 11);
    // gp.addEdge(9, 12);
    // gp.addEdge(9, 10);
    // gp.addEdge(11, 12);
    // gp.addEdge(8, 7);
    // gp.addEdge(7, 6);
    // gp.addEdge(2, 0);
    // gp.addEdge(2, 3);
    // gp.addEdge(3, 5);

    //Kahn 算法求拓扑序列
    // std::vector<int>  vec = gp.topologicalSortKahn();

    //深度优先搜索 逆后序
    // std::vector<int> vec = gp.DepthFirstSearch_reversePost();
    //
    // for (auto vertex : vec)
    // {
    //     std::cout << vertex << "-->";
    // }
    //
    // if (gp.isDAG())
    // {
    //     std::cout << "有向无环图" << std::endl;
    // }
    // else
    // {
    //     std::cout << "有向有环图" << std::endl;
    // }

    // DiGraph reverseGraph = gp.reverse();

    // if (gp.isArrive(6) == true)
    // {
    //     std::cout << "可达!" << std::endl;
    // }
    // else
    // {
    //     std::cout << "不可达!" << std::endl;
    // }

    // std::vector<int> vec = other.neighbor(3);
    // for (int i = 0; i != vec.size(); ++i)
    // {
    //     std::cout << vec.at(i) << std::endl;
    // }

    // std::deque<int> que = gp.path_DFS(5, 0);
    // for (auto i : que)
    // {
    //     std::cout << i << "-->";
    // }

    // std::vector<int> parent = gp.BFS(0);
    // for (int i = 0; i != gp.vertexSize(); ++i)
    // {
    //     std::cout << "[" << i << "]" << parent.at(i) << std::endl;
    // }

    // std::set<int> vs{0, 1, };
    // std::set<int> re = gp.DFS(vs);
    //
    // for (auto vertex : re)
    // {
    //     std::cout << vertex << std::endl;
    // }


    //强连通分量
    DiGraph gp(13);
    gp.addEdge(0, 1);
    gp.addEdge(0, 5);
    gp.addEdge(2, 0);
    gp.addEdge(2, 3);
    gp.addEdge(3, 5);
    gp.addEdge(3, 2);
    gp.addEdge(4, 3);
    gp.addEdge(4, 2);
    gp.addEdge(5, 4);
    gp.addEdge(6, 0);
    gp.addEdge(6, 4);
    gp.addEdge(6, 9);
    gp.addEdge(7, 6);
    gp.addEdge(7, 8);
    gp.addEdge(8, 7);
    gp.addEdge(8, 9);
    gp.addEdge(9, 11);
    gp.addEdge(9, 10);
    gp.addEdge(10, 12);
    gp.addEdge(11, 4);
    gp.addEdge(11, 12);
    gp.addEdge(12, 9);

    std::cout << gp.stronglyConnectedCnt() << std::endl;

    std::cout << gp.stronglyConnectedID(4) << std::endl;


    std::vector<int> vec = gp.ComponentID();
    for (int vertex = 0; vertex != vec.size(); ++vertex)
    {
        std::cout << "[" << vertex << "]: " << vec.at(vertex) << " ";
    }

#endif      //!@有向图

#if 0       //@有权无向图

    EdgeWeightedGraph weightGP(8);
    weightGP.addEdge(Edge(0, 7, 0.16));
    weightGP.addEdge(Edge(0, 2, 0.26));
    weightGP.addEdge(Edge(0, 4, 0.38));
    weightGP.addEdge(Edge(6, 0, 0.58));
    weightGP.addEdge(Edge(1, 7, 0.19));
    weightGP.addEdge(Edge(5, 7, 0.28));
    weightGP.addEdge(Edge(2, 7, 0.34));
    weightGP.addEdge(Edge(4, 7, 0.37));
    weightGP.addEdge(Edge(1, 3, 0.29));
    weightGP.addEdge(Edge(1, 5, 0.32));
    weightGP.addEdge(Edge(1, 2, 0.36));
    weightGP.addEdge(Edge(2, 3, 0.17));
    weightGP.addEdge(Edge(6, 2, 0.4));
    weightGP.addEdge(Edge(3, 6, 0.52));
    weightGP.addEdge(Edge(4, 5, 0.35));
    weightGP.addEdge(Edge(6, 4, 0.93));

    // std::vector<Edge> MSTvec = weightGP.lazyPrim_MST();
    std::vector<Edge> MSTvec = weightGP.kruskal_MST();
    for (auto edge : MSTvec)
    {
         std::cout << edge.v1 << "--" << edge.v2 << std::endl;
    }

    // for (auto elem : weightGP.adj(0))
    // {
    //      std::cout << elem.v1 << "--" << elem.v2 << ": " << elem.weight << std::endl;
    // }
    // std::cout << std::endl;
    // for (auto elem : weightGP.adj(1))
    // {
    //      std::cout << elem.v1 << "--" << elem.v2 << ": " << elem.weight << std::endl;
    // }
    // std::cout << std::endl;
    // for (auto elem : weightGP.adj(2))
    // {
    //      std::cout << elem.v1 << "--" << elem.v2 << ": " << elem.weight << std::endl;
    // }
    // std::cout << std::endl;

#endif      //!@有权无向图

#if 1       //@加权有向图

    EdgeWeightedDiGraph gp(8);
    gp.addEdge(DiEdge{4, 5, 0.35});
    gp.addEdge(DiEdge{5, 4, 0.35});
    gp.addEdge(DiEdge{4, 7, 0.37});
    gp.addEdge(DiEdge{5, 7, 0.28});
    gp.addEdge(DiEdge{7, 5, 0.28});
    gp.addEdge(DiEdge{5, 1, 0.32});
    gp.addEdge(DiEdge{0, 4, 0.38});
    gp.addEdge(DiEdge{0, 2, 0.26});
    gp.addEdge(DiEdge{7, 3, 0.39});
    gp.addEdge(DiEdge{1, 3, 0.29});
    gp.addEdge(DiEdge{2, 7, 0.34});
    gp.addEdge(DiEdge{6, 2, 0.4});
    gp.addEdge(DiEdge{3, 6, 0.52});
    gp.addEdge(DiEdge{6, 0, 0.58});
    gp.addEdge(DiEdge{6, 4, 0.93});

    std::vector<int> vec = gp.SP(0, 6);
    for (int i = 0; i != vec.size(); ++i)
    {
        std::cout << vec[i] << " ";
    }

    // std::vector<std::pair<double , int>> pre = gp.Dijkstra(0);
    // for (int i = 0; i != pre.size(); ++i)
    // {
    //     std::cout << i << ": " << pre.at(i).first << " " << pre.at(i).second << std::endl;
    // }
    // if (gp.isArrive(5, 1))
    // {
    //     std::cout << "Arrive!" << std::endl;
    // }

#endif      //!@加权有向图

    return 0;
}
