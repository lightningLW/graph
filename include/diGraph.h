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
#include <deque>

class DiGraph {
private:
    int m_vertexCnt;                        //顶点总数
    int m_edgeCnt;                          //边总数
    std::vector<std::vector<int>> m_adj;    //邻接矩阵

    /*
     * @brief: 深度优先搜索的辅助函数
     * @param int @v: 顶点v为起始顶点
     * @param std::vector<bool>& @visited: 是否被访问
     * @param std::vector<int>& @parent: 对应索引的来时路
    */
    void _dfsHelper(int v, std::vector<bool>& visited, std::vector<int>& parent) const;

public:
    /*
     * @brief: 构造函数
     * @param int @vertexCnt: 顶点数量
    */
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

    /*
     * @brief: 添加边 v-->w
     * @param int @v:
     * @param int @w:
    */
    void addEdge(int v, int w);

    /*
     * @brief: 以顶点@v为起始点, 深度优先搜索 
     * @param int @v: 起始点
     * @return std::vector<int>: 索引所对应的父节点
    */
    std::vector<int> DFS(int v) const;

    /*
     * @brief: v-->w的顶点路径
     * @param int @v: 起始点
     * @param int @w: 终点
     * @return std::deque<int>: v-->w的顶点路径队列
    */
    std::deque<int> path_DFS(int v, int w) const;
};   //!class DiGraph
#endif // !__DIGRAPH_H__
