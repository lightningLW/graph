/***********************************************************************************************************************
* @file: weightedGraph.h
* @brief: 有向有权图的功能模块
* @date: 2026-12-02
* @update:
* @author: lightningLW
* @note: 基本简单的实现
***********************************************************************************************************************/
#ifndef __WEIGHTGRAPH_H__
#define __WEIGHTGRAPH_H__

#include <vector>

class WeighedGraph {
public:
    struct Edge{
        int m_toVertex;
        double m_weight;
        Edge(int _vertex = 0, double _weight = 0.0) : m_toVertex(_vertex), m_weight(_weight) {}
    }; //!struct Edge
private:
    int m_vertexCnt;
    std::vector<std::vector<Edge>> m_adj;

public:
    WeighedGraph(int cnt) : m_vertexCnt(cnt)
    {
        m_adj.resize(m_vertexCnt);
    }
    ~WeighedGraph() = default;

    /*
     * @brief: 添加边u->w
     * @int u: 顶点u
     * @int w: 顶点w
     * @double weight: u->w的权重
     * @return bool: 是否添加成功
    */
    bool add_edge(int u, int w, double weight);
    //TODO: 删除边

    /*
     * @brief: 判断u->w是否相邻
     * @int u: 顶点u
     * @int w: 顶点w
     * @return bool: u->w是否相邻
     * note: 只是判断u是否到w而不是w到u
    */
    bool isNeighbor(int u, int w) const;

    /*
     * @brief: 打印所有顶点
    */
    void printGraph() const;
}; //!class WeighedGraph

#endif // !__WEIGHTGRAPH_H__
