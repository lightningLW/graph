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
#include <queue>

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

std::vector<std::pair<double, int>> EdgeWeightedDiGraph::Dijkstra(int s) const
{
    //到索引顶点的最短路径的最后一段的父节点 来时路
    std::vector<std::pair<double, int>> pre(m_vertexCnt, std::make_pair(std::numeric_limits<double>::max(), -1));
    pre.at(s) = std::make_pair(0, s);      //起点
    //distTo[] 索引顶点到起点@s的权值
    std::vector<double> distTo(m_vertexCnt, std::numeric_limits<double>::max());
    distTo.at(s) = 0;       //起点到自己本身的权值为0

    //inSPT[] 标记是否已确定加入到最短路径树中
    std::vector<bool> inSPT(m_vertexCnt, false);
    inSPT.at(s) = true;

    //优先队列, 存储其他顶点到起点的距离, 每次处理队首元素, 即最短距离
    using Type_queElem = std::pair<double, DiEdge>;
    std::priority_queue<Type_queElem, std::vector<Type_queElem>, std::greater<Type_queElem>> distTo_que;

    int curVertex = s;
    while (true)
    {
        for (auto neighbor : m_adj.at(curVertex))
        {
            int v2 = neighbor.m_end;
            double weight = neighbor.m_weight;
            //需要relax操作
            if (distTo.at(v2) > distTo.at(curVertex) + weight)
            {
                distTo.at(v2) = distTo.at(curVertex) + weight;
                // distTo_que.push(std::make_pair(distTo.at(v2), v2));
                distTo_que.push(std::make_pair(distTo.at(v2), neighbor));
            }
        }

        auto curMin = distTo_que.top();
        int v1 = curMin.second.m_beg;
        int v2 = curMin.second.m_end;
        distTo_que.pop();
        // if (!inSPT.at(curMin.second))
        if (!inSPT.at(v2))
        {
            inSPT.at(v2) = true;
            pre.at(v2) = std::make_pair(curMin.first, v1);
        }
        if (distTo_que.empty())
        {
            break;
        }
        curVertex = v2;
    }
    return pre;
}

double EdgeWeightedDiGraph::SPvalue(int beg, int end) const
{
    std::vector<std::pair<double, int>> result = Dijkstra(beg);
    return result.at(end).first;
}

std::vector<int> EdgeWeightedDiGraph::SP(int beg, int end) const
{
    std::vector<std::pair<double, int>> res = Dijkstra(beg);
    std::vector<int> tmp_result;
    int curVertex = end;
    while (curVertex != beg)
    {
        tmp_result.push_back(curVertex);
        curVertex = res.at(curVertex).second;
    }
    tmp_result.push_back(curVertex);
    return std::vector<int>(tmp_result.crbegin(), tmp_result.crend());
}
