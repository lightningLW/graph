/***********************************************************************************************************************
* @file: edgeWeightedGraph.h
* @brief: 加权无向图的功能声明模块
* @date: 2026-12-22
* @update:
* @author: lightningLW
***********************************************************************************************************************/
#ifndef __EDGEWEIGHTEDGRAPH_H__
#define __EDGEWEIGHTEDGRAPH_H__

#include <vector>

struct Edge {
    int v1;
    int v2;
    double weight;
    Edge(int _v1 = 0, int _v2 = 0, double _weight = 0.0) : v1(_v1), v2(_v2), weight(_weight) {}
}; //!strcut Edge

class EdgeWeightedGraph {
private:
public:
    //TODO: 构造函数
    EdgeWeightedGraph(int vCnt = 0);
    //TODO: 顶点数
    int vertexCnt() const;
    //TODO: 边数
    int edgeCnt() const;
    //TODO: 返回所有边
    std::vector<Edge> edges() const;
    //TODO: 添加边
    void addEdge(Edge& edge);
    //TODO: 与顶点v相关联的所有边
    std::vector<Edge> adj(int v) const;
}; // !class EdgeWeightedGraph

#endif // !__EDGEWEIGHTEDGRAPH_H__
