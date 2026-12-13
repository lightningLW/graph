/***********************************************************************************************************************
* @file: diGraph.cpp
* @brief: 有向无权图的功能具体实现
* @date: 2026-12-13
* @update:
* @author: lightningLW
* @note: 
***********************************************************************************************************************/

#ifndef __DIGRAPH_H__
#define __DIGRAPH_H__

#include <vector>

class DiGraph {
private:
    int m_vertexCnt;                        //顶点总数
    int m_edgeCnt;                          //边总数
    std::vector<std::vector<int>> m_adj;    //邻接矩阵

public:
    DiGraph(int vertexCnt = 0);
    ~DiGraph() = default;

    //TODO: 反向图
    DiGraph reverse() const;

    //TODO: 顶点数
    int vertexSize() const;

    //TODO: 边数
    int edgeSize() const;

    //TODO: 邻接顶点
    std::vector<int> neighbor(int v) const;

    /*
     * @brief: 判断是否存在 v-->w
     * @param int @v:
     * @param int @w:
     * @return bool
    */
    bool isNeighbor(int v, int w) const;

    //TODO: 添加边
    void addEdge(int v, int w);

    //TODO: 深度优先搜索
    std::vector<int> DFS(int v);
};   //!class DiGraph
#endif // !__DIGRAPH_H__
