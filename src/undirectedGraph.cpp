/***********************************************************************************************************************
* @file: undirectedGraph.cpp
* @brief: 无向无权图的功能具体实现
* @date: 2026-12-12
* @update:
* @author: lightningLW
* @note: 基于graph.h/cpp学习重新实现
***********************************************************************************************************************/

#include "undirectedGraph.h"
#include <algorithm>

UndirectedGraph::UndirectedGraph(int n) : m_VertexCnt(n)
{
    m_adj.resize(m_VertexCnt);
    m_visited.resize(m_VertexCnt, false);

    m_vertexParent_DFS.resize(m_VertexCnt);
    for (int i = 0; i != m_VertexCnt; ++i)
    {
        m_vertexParent_DFS[i] = i;
    }

    m_vertexParent_BFS.resize(m_VertexCnt);
    for (int i = 0; i != m_VertexCnt; ++i)
    {
        m_vertexParent_BFS[i] = i;
    }

    m_twoGraphHelper.resize(m_VertexCnt, 0);
    m_isTwoGraph = true;            //假设初始图是二分图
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
            // for (auto _neighbor : m_adj[neighbor])
            // {
            //     if (_neighbor != s && m_visited[_neighbor] == true)
            //     {
            //         //MARK: 存在环的判定
            //     }
            // }
            _dfsHelper(neighbor);
        }
    }
    return m_vertexParent_DFS;
}

std::vector<int> UndirectedGraph::_bfsHelper(int s, std::deque<int>& vertex_que)
{
    if (vertex_que.empty() == true)
    {
        return m_vertexParent_BFS;
    }
    vertex_que.pop_front();
    for (auto neighbor : m_adj[s])
    {
        if (m_visited[neighbor] == false)
        {
            vertex_que.push_back(neighbor);
            m_vertexParent_BFS[neighbor] = s;
            m_visited[neighbor] = true;
            m_twoGraphHelper[neighbor] = -m_twoGraphHelper[s];
        }
        else        //邻居节点已经被访问了
        {
            if (m_twoGraphHelper[neighbor] == m_twoGraphHelper[s])
            {
                //就不是二分图
                m_isTwoGraph = false;
            }
        }
    }
    for (auto vertex: vertex_que)
    {
        _bfsHelper(vertex, vertex_que);
    }
    return m_vertexParent_BFS;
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

void UndirectedGraph::_reset_vertexParent_BFS()
{
    for (int i = 0; i != m_VertexCnt; ++i)
    {
        m_vertexParent_BFS[i] = i;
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

bool UndirectedGraph::isConntected(int b, int e)
{
    if (b < 0 || b >= m_VertexCnt || e < 0 || e >= m_VertexCnt)
    {
        return false;
    }
    _reset_visited();
    _reset_vertexParent_DFS();
    _dfsHelper(b);
    if (m_visited[e] == true)
    {
        return true;
    }
    return false;
}

std::vector<int> UndirectedGraph::neighbor(int v) const
{
    if (v < 0 || v >= m_VertexCnt)
    {
        return std::vector<int>(0);
    }
    return m_adj[v];
}

bool UndirectedGraph::removeEdge(int b, int e)
{
    if (b < 0 || b >= m_VertexCnt || e < 0 || e >= m_VertexCnt)
    {
        return false;
    }
    if (isNeighbor(b, e) == false)
    {
        return false;
    }
    m_adj[b].erase(std::remove(m_adj[b].begin(), m_adj[b].end(), e), m_adj[b].end());
    m_adj[e].erase(std::remove(m_adj[e].begin(), m_adj[e].end(), b), m_adj[e].end());
    return true;
}

std::vector<std::vector<int>> UndirectedGraph::getConntected()
{
    _reset_visited();
    _reset_vertexParent_DFS();
    std::vector<std::vector<int>> result;
    std::vector<bool> marked(m_VertexCnt, false);
    for (int i = 0; i != m_VertexCnt; ++i)
    {
        if (m_visited[i] == false)
        {
            _dfsHelper(i);
            std::vector<int> tmp;
            for (int j = 0; j != m_VertexCnt; ++j)
            {
                // if (m_vertexParent_DFS[j] != j)
                if (m_visited[j] == true && marked[j] == false)
                {
                    marked[j] = true;
                    tmp.push_back(j);
                }
            }
            result.push_back(tmp);
        }
    }
    return result;
}

std::deque<int> UndirectedGraph::path_DFS(int s, int v)
{
    // _reset_visited();
    // _reset_vertexParent_DFS();
    // _dfsHelper(s);
    if (isConntected(s, v) == false)
    {
        return std::deque<int>(0);
    }
    
    std::deque<int> result;
    int vertex = m_vertexParent_DFS[v];
    result.push_front(v);
    while (vertex != s)
    {
        result.push_front(vertex);
        vertex = m_vertexParent_DFS[vertex];

    }
    result.push_front(s);
    return result;
}

std::vector<int> UndirectedGraph::BFS(int s)
{
    _reset_visited();
    _reset_vertexParent_BFS();
    std::deque<int> vertex_que;
    vertex_que.push_front(s);
    m_visited[s] = true;
    return _bfsHelper(s, vertex_que);
}

std::deque<int> UndirectedGraph::path_BFS(int s, int v)
{
    BFS(s);
    std::deque<int> result;
    int vertex = v;
    while (m_vertexParent_BFS[vertex] != vertex && vertex != s)
    {
        result.push_front(vertex);
        vertex = m_vertexParent_BFS[vertex];
    }

    if (vertex == s)
    {
        result.push_front(vertex);
        return result;
    }
    else
    {
        return std::deque<int>(0);
    }
}

bool UndirectedGraph::isTwoGraph()
{
    _reset_visited();
    _reset_vertexParent_BFS();
    m_isTwoGraph = true;
    std::fill(m_twoGraphHelper.begin(), m_twoGraphHelper.end(), 0);
    std::deque<int> que;
    for (int i = 0; i != m_VertexCnt; ++i)
    {
        if (m_visited[i] == false)
        {
            que.push_front(i);
            m_visited[i] = true;
            m_twoGraphHelper[i] = -1;
            _bfsHelper(i, que);
        }
    }
    return m_isTwoGraph;
}

//MARK: 判定环 (ignore)
// bool UndirectedGraph::isCycle()
// {
//     std::vector<std::vector<int>> connecteds = getConntected();
//     for (int i = 0; i != connecteds.size(); ++i)
//     {
//         _reset_visited();
//         _reset_vertexParent_DFS();
//         _dfsHelper(connecteds[i][0]);
//     }
// }
