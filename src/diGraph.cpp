/***********************************************************************************************************************
* @file: diGraph.h
* @brief: 有向无权图的功能声明
* @date: 2026-12-13
* @update:
* @author: lightningLW
* @note: 
***********************************************************************************************************************/

#include "diGraph.h"

DiGraph::DiGraph(int vertexCnt) : m_vertexCnt(vertexCnt)
{
    m_adj.resize(m_vertexCnt);
    m_edgeCnt = 0;
}

void DiGraph::addEdge(int v, int w)
{
    if (isNeighbor(v, w) == true)
    {
        return;
    }
    m_adj.at(v).push_back(w);
    ++m_edgeCnt;
}

bool DiGraph::isNeighbor(int v, int w) const
{
    auto iter = std::find(m_adj.at(v).begin(), m_adj.at(v).end(), w);
    return !(iter == m_adj.at(v).end());
}
