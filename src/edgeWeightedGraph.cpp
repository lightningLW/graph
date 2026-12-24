/***********************************************************************************************************************
* @file: edgeWeightedGraph.cpp
* @brief: 加权无向图的功能实现模块
* @date: 2026-12-24
* @update:
* @author: lightningLW
***********************************************************************************************************************/

#include "edgeWeightedGraph.h"

EdgeWeightedGraph::EdgeWeightedGraph(int vCnt) : m_vertexCnt(vCnt)
{
    m_adj.resize(m_vertexCnt);
}

int EdgeWeightedGraph::vertexCnt() const
{
    return m_vertexCnt;
}

int EdgeWeightedGraph::edgeCnt() const
{
    return m_edgeCnt;
}

std::vector<Edge> EdgeWeightedGraph::edges() const
{
    return m_edges;
}

void EdgeWeightedGraph::addEdge(const Edge &edge)
{
    int v1 = edge.v1;
    int v2 = edge.v2;
    for (auto edge_v1 : m_adj.at(v1))
    {
        if (edge_v1.v2 == v2)
        {
            return;
        }
    }
    m_adj.at(v1).push_back(edge);
    m_adj.at(v2).push_back(edge);
    m_edges.push_back(edge);
}

std::vector<Edge> EdgeWeightedGraph::adj(int v) const
{
    return m_adj.at(v);
}
