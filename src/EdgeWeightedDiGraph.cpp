/***********************************************************************************************************************
* @file: EdgeWeightedDiGraph.cpp
* @brief: 加权有向图的具体实现模块
* @date: 2026-12-25
* @update:
* @author: lightningLW
* @note:
***********************************************************************************************************************/

#include "EdgeWeightedDiGraph.h"
#include <algorithm>

EdgeWeightedDiGraph::EdgeWeightedDiGraph(int vCnt) : m_vertexCnt(vCnt)
{
    m_adj.resize(vCnt);
}

void EdgeWeightedDiGraph::addEdge(const DiEdge &e)
{
    int beg = e.m_beg;
    auto iter = std::find(m_adj.at(beg).begin(), m_adj.at(beg).end(), e);
    if (iter == m_adj.at(beg).end())        //不存在了
    {
        m_adj.at(beg).push_back(e);
        m_edges.push_back(e);
    }
    else                                    //已经存在, 更新weight
    {
        if (iter->m_weight != e.m_weight)   //权重发生变化了, 需要更新
        {
            iter->m_weight = e.m_weight;    //更新邻接矩阵边的权重
            //更新图边的集合的权值
            auto it = std::find(m_edges.begin(), m_edges.end(), e);
            it->m_weight = e.m_weight;
        }
    }
}

int EdgeWeightedDiGraph::vertexCnt() const
{
    return m_vertexCnt;
}

int EdgeWeightedDiGraph::edgeCnt() const
{
    return m_edges.size();
}

std::vector<DiEdge> EdgeWeightedDiGraph::allEdges() const
{
    return m_edges;
}

std::vector<DiEdge> EdgeWeightedDiGraph::adj(int beg) const
{
    return m_adj.at(beg);
}
