/***********************************************************************************************************************
* @file: undirectedGraph.cpp
* @brief: 无向无权图的功能具体实现
* @date: 2026-12-12
* @update:
* @author: lightningLW
* @note: 基于graph.h/cpp学习重新实现
***********************************************************************************************************************/

#include "undirectedGraph.h"

UndirectedGraph::UndirectedGraph(int n) : m_VertexCnt(n)
{
    m_adj.resize(m_VertexCnt);
    m_visited.resize(m_VertexCnt, false);
    m_vertexParent_DFS.resize(m_VertexCnt);
    for (int i = 0; i != m_VertexCnt; ++i)
    {
        m_vertexParent_DFS[i] = i;
    }
}

bool UndirectedGraph::addEdge(int v, int s)
{
    if (v < 0 || v >= m_VertexCnt || s < 0 || s >= m_VertexCnt)
    {
        return false;
    }
    if (isNeighbor(v, s) == true)
    {
        return true;            //当顶点v/s已经是邻居了, 就不重复添加边了
    }
    m_adj[v].push_back(s);
    m_adj[s].push_back(v);
    return true;
}

bool UndirectedGraph::isNeighbor(int v, int s) const
{
    auto iter = std::find(m_adj[v].begin(), m_adj[v].end(), s);
    if (iter == m_adj[v].end())         //如果等于end(), 证明没有找到s, 所以不是邻居
    {
        return false;
    }
    else
    {
        return true;
    }
}

std::vector<int> UndirectedGraph::_dfsHelper(int s)
{
    std::vector<int> resultVec(m_VertexCnt, -1);
    if (s < 0 || s >= m_VertexCnt)
    {
        return m_vertexParent_DFS;
    }
    if (m_visited[s] == true)
    {
        return m_vertexParent_DFS;
    }
    m_visited[s] = true;
    for (auto neighbor : m_adj[s])
    {
        if (m_visited[neighbor] == false)
        {
            m_vertexParent_DFS[neighbor] = s;
            _dfsHelper(neighbor);
        }
    }
    return m_vertexParent_DFS;
}

void UndirectedGraph::_reset_visited()
{
    std::fill(m_visited.begin(), m_visited.end(), false);
}

void UndirectedGraph::_reset_vertexParent_DFS()
{
    for (int i = 0; i != m_VertexCnt; ++i)
    {
        m_vertexParent_DFS[i] = i;
    }
}

std::vector<int> UndirectedGraph::DFS(int s)
{
    _reset_visited();
    _reset_vertexParent_DFS();
    return _dfsHelper(s);
}

int UndirectedGraph::size() const
{
    return m_VertexCnt;
}
