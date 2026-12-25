/***********************************************************************************************************************
* @file: edgeWeightedGraph.cpp
* @brief: 加权无向图的功能实现模块
* @date: 2026-12-24
* @update:
* @author: lightningLW
***********************************************************************************************************************/

#include "edgeWeightedGraph.h"
#include <queue>
#include <algorithm>
#include "union_find.h"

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

std::vector<Edge> EdgeWeightedGraph::lazyPrim_MST() const
{
    std::vector<bool> inMSTmarked(m_vertexCnt, false);              //标记顶点是否在最小生成树中
    //横切边优先队列
    //小根堆, 最小元素在队首
    std::priority_queue<Edge, std::vector<Edge>, std::greater<Edge>> crossCutEdge;       
    //假设从顶点0开始往MST中加入顶点
    int curVertex = 0;
    inMSTmarked.at(curVertex) = true;
    for (auto edge : adj(curVertex))
    {
        crossCutEdge.push(edge);
    }
    //遍历横切边优先队列, 取队首加入MST
    std::vector<Edge> result;
    while (!crossCutEdge.empty() && result.size() != m_vertexCnt - 1)
    {
        //获取边的顶点信息
        Edge topEdge = crossCutEdge.top();
        crossCutEdge.pop();                 //弹出队首边
        int v1 = topEdge.v1;
        int v2 = topEdge.v2;
        //如果最小边的两个顶点都在MST中, 该边失效
        if (inMSTmarked.at(v1) && inMSTmarked.at(v2))
        {
            continue;
        }
        result.push_back(topEdge);          //将队首边压入最小生成树
        if (inMSTmarked.at(v1) == true)
        {
            curVertex = v1;
        }
        else
        {
            curVertex = v2;
        }
        //将权值最小边的另一个顶点加入MST
        int joinVertex = topEdge.anotherVertex(curVertex);
        inMSTmarked.at(joinVertex) = true;
        //新加入顶点的横切边加入到优先队列中
        for (auto edge : adj(joinVertex))
        {
            crossCutEdge.push(edge);
        }
    }
    return result;
}

std::vector<Edge> EdgeWeightedGraph::kruskal_MST() const
{
    //并查集
    Union_find  unionSet(m_vertexCnt);

    std::vector<Edge> tmp = m_edges;
    std::sort(tmp.begin(), tmp.end(), std::less<Edge>());
    std::vector<Edge> result;
    for (auto edge : tmp)
    {
        double v1 = edge.v1;
        double v2 = edge.v2;

        //两个顶点合并, 如果已经在一个集合中, 返回false;否则返回true
        bool isConntected = unionSet.unite(v1, v2);
        if (!isConntected)
        {
            continue;
        }
        result.push_back(edge);
        if (result.size() == m_vertexCnt - 1)
        {
            break;
        }
    }
    return result;
}
