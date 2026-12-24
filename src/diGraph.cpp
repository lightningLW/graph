/***********************************************************************************************************************
* @file: diGraph.h
* @brief: 有向无权图的功能具体实现文件
* @date: 2026-12-13
* @update:
* @author: lightningLW
* @note: 
***********************************************************************************************************************/

#include "diGraph.h"
#include <algorithm>

DiGraph::DiGraph(int vertexCnt) : m_vertexCnt(vertexCnt)
{
    m_adj.resize(m_vertexCnt);
    m_edgeCnt = 0;
    m_componentCnt = 0;
    m_componentID.resize(m_vertexCnt, -1);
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

// void DiGraph::_dfsHelper(int v, std::vector<bool>& visited, std::vector<int>& parent) const
void DiGraph::_dfsHelper(int v, std::vector<bool>& visited, std::vector<int>& parent, std::vector<int>& vertexSeq, bool isPre) const
{
    if (visited.at(v))
    {
        return;
    }
    visited.at(v) = true;
    if (parent.at(v) == -1)
    {
        parent.at(v) = v;
    }
    if (isPre)
    {
        vertexSeq.push_back(v);
    }
    for (auto neighbor : m_adj.at(v))
    {
        if (!visited.at(neighbor))
        {
            parent.at(neighbor) = v;
            _dfsHelper(neighbor, visited, parent, vertexSeq, isPre);
        }
    }
    if (!isPre)
    {
        vertexSeq.push_back(v);
    }
}

std::vector<int> DiGraph::DFS(int v) const
{
    std::vector<bool> visited(m_vertexCnt, false);
    std::vector<int> parent(m_vertexCnt, -1);
    std::vector<int> vertexSeq;
    _dfsHelper(v, visited, parent, vertexSeq);
    return parent;
}

std::set<int> DiGraph::DFS(const std::set<int>& vertexs) const
{
    std::set<int> result;
    for (int vertex = 0; vertex != m_vertexCnt; ++vertex)
    {
        result.insert(vertex);
    }

    std::vector<std::vector<int>> parents;
    for (auto iter = vertexs.begin(); iter != vertexs.end(); ++iter)
    {
        parents.push_back(DFS(*iter));
    }
    for (auto parent : parents)
    {
        for (int curVertex = 0; curVertex != m_vertexCnt; ++curVertex)
        {
            if (parent.at(curVertex) == -1)
            {
                result.erase(curVertex);
            }
        }
    }
    return result;
}

std::deque<int> DiGraph::path_DFS(int v, int w) const
{
    std::vector<int> vec = DFS(v);
    int parentVertex = vec[w];              //如果不可达w, 那么w的父顶点应该为-1

    std::deque<int> result;
    result.push_front(w);

    while (parentVertex != -1 && parentVertex != v)
    {
        result.push_front(parentVertex);
        parentVertex = vec[parentVertex];
    }
    if (parentVertex == v)
    {
        result.push_front(parentVertex);
        return result;
    }
    else
    {
        return std::deque<int>(0);
    }
}

std::vector<int> DiGraph::neighbor(int v) const
{
    return m_adj.at(v);
}

int DiGraph::vertexSize() const
{
    return m_vertexCnt;
}

int DiGraph::edgeSize() const
{
    return m_edgeCnt;
}

bool DiGraph::isArrive(int v) const
{
    //就是判断一个顶点是否存在 入度
    DiGraph reverseGraph = reverse();
    return !(reverseGraph.neighbor(v).empty() == true);
}

DiGraph DiGraph::reverse() const
{
    DiGraph neg_diGraph(m_vertexCnt);
    for (int curVertex = 0; curVertex != m_vertexCnt; ++curVertex)
    {
        for (auto neighbor : m_adj.at(curVertex))
        {
            neg_diGraph.addEdge(neighbor, curVertex);
        }
    }
    return neg_diGraph;
}

void DiGraph::_bfsHelper(int v, std::vector<bool>& visited, std::deque<int>& queHelper, std::vector<int>& parent) const
{
    if (visited.at(v) == true)
    {
        return;
    }
    if (parent.at(v) == -1)
    {
        parent.at(v) = v;
    }
    visited.at(v) = true;
    queHelper.pop_front();

    for (auto neighbor_out : m_adj.at(v))
    {
        if (visited.at(neighbor_out) == false && parent.at(neighbor_out) == -1)
        {
            parent.at(neighbor_out) = v;
            queHelper.push_back(neighbor_out);
        }
    }

    for (auto vertex_que : queHelper)
    {
        _bfsHelper(vertex_que, visited, queHelper, parent);
    }
}

std::vector<int> DiGraph::BFS(int v) const
{
    std::vector<bool> visited(m_vertexCnt, false);
    std::deque<int> queHelper;
    std::vector<int> parent(m_vertexCnt, -1);

    queHelper.push_back(v);
    _bfsHelper(v, visited, queHelper, parent);

    return parent;
}

std::vector<int> DiGraph::topologicalSortKahn() const
{
    //获取每个顶点的入度
    DiGraph reverseGP = reverse();
    std::vector<int> inDegree(m_vertexCnt, 0);
    std::queue<int> que_inDegree_0;
    for (int vertex = 0; vertex != m_vertexCnt; ++vertex)
    {
        int tmp = reverseGP.neighbor(vertex).size();
        inDegree.at(vertex) = tmp;
        //将入度为零的顶点加入队列
        if (tmp == 0)
        {
            que_inDegree_0.push(vertex);
        }
    }
    std::vector<int> result;
    _topologicalSortKahnHelper(inDegree, que_inDegree_0, result);
    if (result.size() < m_vertexCnt)
    {
        result.clear();
    }
    return result;
}

void DiGraph::_topologicalSortKahnHelper(std::vector<int>& inDegree, std::queue<int>& que_inDegree_0, std::vector<int>& result) const
{
    if (que_inDegree_0.empty())
    {
        return;
    }
    int curVertex = que_inDegree_0.front();
    que_inDegree_0.pop();
    result.push_back(curVertex);
    for (int neighbor : neighbor(curVertex))
    {
        inDegree.at(neighbor) -= 1;
        if (inDegree.at(neighbor) == 0)
        {
            que_inDegree_0.push(neighbor);
        }
    }
    _topologicalSortKahnHelper(inDegree, que_inDegree_0, result);
}

bool DiGraph::isDAG() const
{
    //获取每个顶点的入度
    DiGraph reverseGP = reverse();
    std::vector<int> inDegree(m_vertexCnt, 0);
    std::queue<int> que_inDegree_0;
    for (int vertex = 0; vertex != m_vertexCnt; ++vertex)
    {
        int tmp = reverseGP.neighbor(vertex).size();
        inDegree.at(vertex) = tmp;
        //将入度为零的顶点加入队列
        if (tmp == 0)
        {
            que_inDegree_0.push(vertex);
        }
    }

    std::vector<int> result;
    _topologicalSortKahnHelper(inDegree, que_inDegree_0, result);
    return !(result.size() < m_vertexCnt);
}

std::vector<int> DiGraph::DepthFirstSearch_pre() const
{
    std::vector<bool> visited(m_vertexCnt, false);
    std::vector<int> parent(m_vertexCnt, -1);
    std::vector<int> vertexSeq;
    for (int v = 0; v != m_vertexCnt; ++v)
    {
        if (visited.at(v) == false)
        {
            _dfsHelper(v, visited, parent, vertexSeq, true);
        }
    }
    return vertexSeq;
}

std::vector<int> DiGraph::DepthFirstSearch_post() const
{
    std::vector<bool> visited(m_vertexCnt, false);
    std::vector<int> parent(m_vertexCnt, -1);
    std::vector<int> vertexSeq;
    for (int v = 0; v != m_vertexCnt; ++v)
    {
        if (visited.at(v) == false)
        {
            _dfsHelper(v, visited, parent, vertexSeq, false);
        }
    }
    return vertexSeq;
}

std::vector<int> DiGraph::DepthFirstSearch_reversePost() const
{
    if (isDAG() == false)
    {
        return std::vector<int>(0); 
    }
    std::vector<bool> visited(m_vertexCnt, false);
    std::vector<int> parent(m_vertexCnt, -1);
    std::vector<int> vertexSeq;
    for (int v = 0; v != m_vertexCnt; ++v)
    {
        if (visited.at(v) == false)
        {
            _dfsHelper(v, visited, parent, vertexSeq, false);
        }
    }
    std::vector<int> result;
    for (auto iter = vertexSeq.rbegin(); iter != vertexSeq.rend(); ++iter)
    {
        result.push_back(*iter);
    }
    return result;
}

void DiGraph::_StronglyConnectedComponentHelper_kosaraju()
{
    //第一次原图DFS, 遍历所有顶点, 依次将最深的顶点压入栈, 没有出度
    std::vector<int> vecQue = DepthFirstSearch_post();
    std::stack<int> stk;
    for (auto vertex : vecQue)
    {
        stk.push(vertex);
    }

    //第二次逆图DFS, 根据原图的DFS的stack的顺序遍历顶点
    std::vector<bool> visited(m_vertexCnt, false);
    DiGraph reverseGp = reverse();
    while (!stk.empty())
    {
        int vertex = stk.top();
        if (visited.at(vertex) == false)
        {
            ++m_componentCnt;
            reverseGp._dfsHelper_kosaraju(vertex, visited, m_componentCnt - 1);
        }
        stk.pop();
    }
    //C++的访问控制以类为单位, 不按具体对象实例区分
    //同一类的成员函数可以访问任意一个同类对象的私有成员
    m_componentID = reverseGp.m_componentID;
}

bool DiGraph::reachable(int v, int u) const
{
    std::vector<int> parent = DFS(v);
    if (parent.at(u) == -1)
    {
        return false;
    }
    return true;
}

bool DiGraph::stronglyConnected(int v, int w) const
{
    return (reachable(v, w) && reachable(w, v));
}

void DiGraph::_dfsHelper_kosaraju(int v, std::vector<bool>& visited, int componentID)
{
    if (visited.at(v))
    {
        return;
    }
    visited.at(v) = true;
    m_componentID.at(v) = componentID;
    for (auto neighbor : m_adj.at(v))
    {
        if (!visited.at(neighbor))
        {
            _dfsHelper_kosaraju(neighbor, visited, componentID);
        }
    }
}

std::vector<int> DiGraph::ComponentID()
{
    if (m_componentCnt == 0)
    {
        _StronglyConnectedComponentHelper_kosaraju();
    }
    return m_componentID;
}

int DiGraph::stronglyConnectedCnt()
{
    if (m_componentCnt == 0)
    {
        _StronglyConnectedComponentHelper_kosaraju();
    }
    return m_componentCnt;
}

int DiGraph::stronglyConnectedID(int v)
{
    if (m_componentCnt == 0)
    {
        _StronglyConnectedComponentHelper_kosaraju();
    }
    return m_componentID.at(v);
}
