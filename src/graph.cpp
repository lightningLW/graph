/***********************************************************************************************************************
* @file: graph.cpp
* @brief: 无向无权图的功能模块的实现
* @date: 2026-12-02
* @update:
* @author: lightningLW
* @note: 基本简单的实现
***********************************************************************************************************************/

#include "graph.h"
#include <algorithm>

bool Graph::add_edge(int u, int w)
{
    if (u == w || u < 0 || u >= m_Vcnt || w < 0 || w >= m_Vcnt)
    {
        return false;
    }
    if (is_neighbor(u, w))
    {
        return false;
    }

    m_adj[u].push_back(w);
    // std::sort(m_adj[u].begin(), m_adj[u].end());
    // m_adj[u].erase(std::unique(m_adj[u].begin(), m_adj[u].end()), m_adj[u].end());

    m_adj[w].push_back(u);
    // std::sort(m_adj[w].begin(), m_adj[w].end());
    // m_adj[w].erase(std::unique(m_adj[w].begin(), m_adj[w].end()), m_adj[w].end());

    return true;
}

void Graph::print_graph() const
{
    for (int i = 0; i != m_Vcnt; ++i)
    {
        if (!m_adj[i].empty())
        {
            std::cout << "第" << i << "顶点的邻接顶点: ";
        }
        for (auto elem : m_adj[i])
        {
            std::cout << elem << "\t";
        }
        if (!m_adj[i].empty())
        {
            std::cout << std::endl;
        }
    }
}

const std::vector<int>& Graph::get_neighbors(int v) const
{
    return m_adj[v];
}

bool Graph::remove_edge(int u, int w)
{
    auto iter = std::find(m_adj[u].begin(), m_adj[u].end(), w);
    auto it1 = m_adj[u].erase(iter);
    iter = std::find(m_adj[w].begin(), m_adj[w].end(), u);
    auto it2 = m_adj[w].erase(iter);
    return (it1 != m_adj[u].end()) && (it2 != m_adj[w].end());
}


bool Graph::is_neighbor(int u, int w) const
{
    if (u == w || u < 0 || u >= m_Vcnt || w < 0 || w >= m_Vcnt)
    {
        return false;
    }

    auto iter = std::find(m_adj[u].begin(), m_adj[u].end(), w);
    if (iter != m_adj[u].end())
    {
        return true;
    }
    else
    {
        return false;
    }
}

void Graph::_DFS(int s)
{
    if (s < 0 || s >= m_Vcnt)
    {
        return;
    }
    if (m_visited[s] == true)
    {
        return;
    }
    m_visited[s] = true;
    // std::cout << "[" << s << "]" << "-->";
    if (m_connectedGraphCnt >= 1)
    {
        m_connectedGraph[m_connectedGraphCnt - 1].push_back(s);
    }
    for (auto elem : m_adj[s])
    {
        if (m_visited[elem] == false)
        {
            _DFS(elem);
        }
    }
}

void Graph::_lastPath_DFS(int s, int* parentVertex)
{
    if (s < 0 || s >= m_Vcnt)
    {
        return;
    }
    if (m_visited[s] == true)
    {
        return;
    }
    m_visited[s] = true;
    // std::cout << "[" << s << "]" << "-->";
    for (auto elem : m_adj[s])
    {
        if (m_visited[elem] == false)
        {
            parentVertex[elem] = s;
            for (int j : m_adj[elem])
            {
                if (m_visited[j] == true && j != s)       //有环
                {
                    m_isCycle = true;
                }
            }
            _lastPath_DFS(elem, parentVertex);
        }
    }
}

void Graph::_lastPath_BFS(int* parentVertex)
{
    if (m_queueBFS.empty())
    {
        return;
    }
    for (auto elem : m_queueBFS)
    {
        m_visited[elem] = true;
        m_queueBFS.pop_front();
        for (auto neighbor : m_adj[elem])
        {
            if (m_visited[neighbor] == false)
            {
                m_visited[neighbor] = true;
                parentVertex[neighbor] = elem;
                m_queueBFS.push_back(neighbor);
            }
        }
    }
    _lastPath_BFS(parentVertex);
}

std::vector<int> Graph::path_DFS(int s, int d)
{
    std::vector<int> res;
    if (s < 0 || s >= m_Vcnt || d < 0 || d >= m_Vcnt)
    {
        res.push_back(-1);
        return res;
    }
    int parentVertex[m_Vcnt];
    std::fill(parentVertex, parentVertex+m_Vcnt, -1);

    _reset_visited();
    _lastPath_DFS(s, parentVertex);
    // for (int i = 0; i != m_Vcnt; ++i)
    // {
    //     std::cout << i << ": " << parentVertex[i] << std::endl;
    // }
    if (parentVertex[d] == -1)
    {
        res.push_back(-1);
        return res;
    }
    int target = d;
    while (target != s)
    {
        res.push_back(target);
        target = parentVertex[target];
    }
    res.push_back(target);
    return res;
}

std::vector<int> Graph::path_BFS(int s, int d)
{
    std::vector<int> res;
    if (s < 0 || s >= m_Vcnt || d < 0 || d >= m_Vcnt)
    {
        res.push_back(-1);
        return res;
    }

    int parentVertex[m_Vcnt];
    std::fill(parentVertex, parentVertex + m_Vcnt, -1);         //将每个顶点的父顶点置为-1

    _reset_visited();       //每个顶点置为没有被访问
    m_queueBFS.clear();
    m_queueBFS.push_back(s);
    _lastPath_BFS(parentVertex);

    if (parentVertex[d] == -1)
    {
        res.push_back(-1);
        return res;
    }
    int target = d;
    while (target != s)
    {
        res.push_back(target);
        target = parentVertex[target];
    }
    res.push_back(target);
    return res;
}

size_t Graph::vertex_cnt() const
{
    return m_Vcnt;
}

void Graph::_connectedGraphHelper()
{
    _reset_visited();
    m_connectedGraphCnt = 0;
    m_connectedGraph.clear();

    for (int i = 0; i != m_Vcnt; ++i)
    {
        if (m_visited[i] == false)
        {
            ++m_connectedGraphCnt;
            m_connectedGraph.resize(m_connectedGraphCnt);
            _DFS(i);
        }
    }
}

bool Graph::isCycle()
{
    int parentVertex[m_Vcnt];
    std::fill(parentVertex, parentVertex+m_Vcnt, -1);

    _reset_visited();
    for (int i = 0; i != m_Vcnt; ++i)
    {
        _lastPath_DFS(i, parentVertex);
    }
    return m_isCycle;
}

void Graph::_is_twoGraph(int v)
{
    if (m_visited[v] == true)
    {
        return;
    }
    m_visited[v] = true;
    if (m_vertexColor[v] == Color::NO)
    {
        m_vertexColor[v] = Color::RED;
    }
    for (auto neighbor : m_adj[v])
    {
        if (m_visited[neighbor] == false)
        {
            if (m_vertexColor[neighbor] == Color::NO)           //需要对邻居进行染色
            {
                if (m_vertexColor[v] == Color::RED)
                {
                    m_vertexColor[neighbor] = Color::BLACK;
                }
                else
                {
                    m_vertexColor[neighbor] = Color::RED;
                }
            }
            else
            {
                if (m_vertexColor[neighbor] == m_vertexColor[v])
                {
                    m_isTwoGraph = false;
                }
            }
            _is_twoGraph(neighbor);
        }
        else
        {
            if (m_vertexColor[neighbor] == m_vertexColor[v])
            {
                m_isTwoGraph = false;
            }
        }
    }

}
