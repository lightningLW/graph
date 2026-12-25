/***********************************************************************************************************************
* @file: edgeWeightedGraph.h
* @brief: 加权无向图的功能声明模块
* @date: 2026-12-22
* @update:
* @author: lightningLW
***********************************************************************************************************************/
#ifndef __EDGEWEIGHTEDGRAPH_H__
#define __EDGEWEIGHTEDGRAPH_H__

#include <vector>

struct Edge {
    int v1;
    int v2;
    double weight;
    Edge(int _v1 = 0, int _v2 = 0, double _weight = 0.0) : v1(_v1), v2(_v2), weight(_weight) {}
    // operator<
    bool operator<(const Edge& other) const
    {
        return weight < other.weight;
    }
    // operator>
    bool operator>(const Edge& other) const
    {
        return weight > other.weight;
    }

    /*
     * @brief: 求另一个顶点编号 
     * @param int @v: 其一顶点编号
     * @return int: 如果@v不是边的两端顶点之一, 返回-1
    */
    int anotherVertex(int v) const
    {
        if (v == v1)
        {
            return v2;
        }
        else if (v == v2)
        {
            return v1;
        }
        else
        {
            return -1;
        }
    }

    //operator==
    // bool operator==(const Edge& other) const
    // {
    //     if (v1 == other.v1)
    //     {
    //         return v2 == other.v2;
    //     }
    //     else if (v1 == other.v2)
    //     {
    //         return v2 == other.v1;
    //     }
    //     else
    //     {
    //         return false;
    //     }
    // }
}; //!strcut Edge

class EdgeWeightedGraph {
private:
    int m_vertexCnt;                //顶点数量
    int m_edgeCnt;                  //边数量
    std::vector<std::vector<Edge>> m_adj;        //顶点索引的邻接矩阵
    std::vector<Edge> m_edges;        //图的边
public:
    /*
     * @brief: 构造函数
     * @param int @vCnt: 图的顶点数量
    */
    EdgeWeightedGraph(int vCnt = 0);
    //析构函数
    ~EdgeWeightedGraph() = default;

    /*
     * @brief: 获取图的顶点数量
    */
    int vertexCnt() const;

    /*
     * @brief: 获取图的边数量
    */
    int edgeCnt() const;

    /*
     * @brief: 获取图的所有边
     * @return std::vector:
    */
    std::vector<Edge> edges() const;

    /*
     * @brief: 添加边@edge到图中
     * @param const Edge& @edge: 边
    */
    void addEdge(const Edge& edge);

    /*
     * @brief: 获取与顶点关联的所有边
     * @param int @v: 顶点v
     * @return std::vector<Edge>:
    */
    std::vector<Edge> adj(int v) const;

    /*
     * @brief: 延时prim求最小生成树MST 
     * @return std::vector: MST边的集合
    */
    std::vector<Edge> lazyPrim_MST() const;

    /*
     * @brief: 即时prim算法求MST
     * @return std::vector: MST边的集合
    */
    //TODO: 即时prim算法求MST
    //需要索引最小优先队列, C++标准库没有提供, 需要自己实现(暂不实现)
    std::vector<Edge> prim_MST() const;

    /*
     * @brief: 克鲁斯卡尔Kruskal算法 求最小生成树MST
     * @return std::vector<Edge> 最小生成树的边集合
     * @note 利用并查集(Union find)判断是否成环
    */
    std::vector<Edge> kruskal_MST() const;
}; // !class EdgeWeightedGraph

#endif // !__EDGEWEIGHTEDGRAPH_H__
