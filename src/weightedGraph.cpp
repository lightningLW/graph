/***********************************************************************************************************************
* @file: weightedGraph.cpp
* @brief: 有向有权图的功能实现模块
* @date: 2026-12-02
* @update:
* @author: lightningLW
* @note: 基本简单的实现
***********************************************************************************************************************/

#include "weightedGraph.h"
#include <iostream>

bool WeighedGraph::add_edge(int u, int w, double weight)
{
    if (u == w || u < 0 || u >= m_vertexCnt || w < 0 || w >= m_vertexCnt)
    {
        return false;
    }
    if (isNeighbor(u, w))
    {
        return false;
    }
    else
    {
        m_adj[u].push_back(Edge(w, weight));
        return true;
    }
}

bool WeighedGraph::isNeighbor(int u, int w) const
{
    if (u == w || u < 0 || u >= m_vertexCnt || w < 0 || w >= m_vertexCnt)
    {
        return false;
    }
    for (auto elem : m_adj[u])
    {
        if (elem.m_toVertex == w)
        {
            return true;
        }
    }
    return false;
}

void WeighedGraph::printGraph() const
{
    for (int i = 0; i != m_vertexCnt; ++i)
    {
        auto curVertex = m_adj[i];
        if (!curVertex.empty())
        {
            std::cout << i << ": ";
            for (auto elem : curVertex)
            {
                std::cout << "[" << elem.m_toVertex << ", " << elem.m_weight << "]" << "\t";
            }
            std::cout << std::endl;
        }
    }
}
