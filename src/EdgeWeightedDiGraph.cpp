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
    m_inDegree.resize(vCnt);
}

void EdgeWeightedDiGraph::addEdge(const DiEdge &e)
{
    int beg = e.m_beg;
    auto iter = std::find(m_adj.at(beg).begin(), m_adj.at(beg).end(), e);
    if (iter == m_adj.at(beg).end())        //不存在了
    {
        m_adj.at(beg).push_back(e);
        m_inDegree.at(e.m_end).push_back(e);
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
            //更新入度边e的权值
            it = std::find(m_inDegree.at(e.m_end).begin(), m_inDegree.at(e.m_end).end(), e);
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

std::vector<DiEdge> EdgeWeightedDiGraph::_bfsHelper(int beg, std::vector<DiEdge>& edgeTo, std::vector<bool> visited, std::queue<int>& que) const
{
    if (que.empty())
    {
        return edgeTo;
    }
    que.pop();
    visited.at(beg) = true;
    std::vector<DiEdge> curAdj = m_adj.at(beg);
    for (auto edge : curAdj)
    {
        if (!visited.at(edge.m_end))
        {
            que.push(edge.m_end);
            edgeTo.at(edge.m_end) = edge;
            visited[edge.m_end] = true;
        }
    }
    while (!que.empty())
    {
        int v = que.front();
        return _bfsHelper(v, edgeTo, visited, que);
    }
    return edgeTo;
}

std::vector<DiEdge> EdgeWeightedDiGraph::BFS(int beg) const
{
    std::vector<DiEdge> result(m_vertexCnt);
    std::vector<bool> visited(m_vertexCnt, false);
    std::queue<int> que;        //广度优先搜索的队列
    que.push(beg);
    return _bfsHelper(beg, result, visited, que);
}

bool EdgeWeightedDiGraph::isArrive(int beg, int end) const
{
    if (beg == end)
    {
        return true;
    }
    std::vector<DiEdge> vec = BFS(beg);
    if (vec.at(end) == DiEdge{})
    {
        return false;
    }
    else
    {
        return true;
    }
}
