/***********************************************************************************************************************
* @file: undirectedGraph.h
* @brief: 无向无权图的功能模块
* @date: 2026-12-12
* @update:
* @author: lightningLW
* @note: 基于graph.h/cpp学习重新实现
***********************************************************************************************************************/

#ifndef __UNDIRECTEDGRAPH_H__
#define __UNDIRECTEDGRAPH_H__

#include <vector>

class UndirectedGraph {
private:
    int m_VertexCnt;                            //顶点数量
    std::vector<std::vector<int>> m_adj;        //邻接矩阵
    std::vector<bool> m_visited;                //是否被访问
    std::vector<int> m_vertexParent_DFS;        //当以某个顶点深度优先搜索时, 连通分量中的顶点的父顶点(来时路)

    /*
     * @brief: DFS深度优先搜索 辅助函数
     * @param size_t @s: 以该顶点为起始顶点深度优先搜索
     * @return std::vector<int>: 返回以顶点s为起始的其他顶点的来时路
    */
    std::vector<int> _dfsHelper(int s);

    /*
     * @brief: 重置m_visited为false
    */
    void _reset_visited();

    /*
     * @brief: 重置m_vertexParent_DFS为初始状态
    */
    void _reset_vertexParent_DFS();
public:
    /*
     * @brief: 构造函数
     * @param size_t @n: 无向图的顶点数目
    */
    UndirectedGraph(int n);
    ~UndirectedGraph() = default;

    /*
     * @brief: 添加边
     * @param size_t @v: 顶点v
     * @param size_t @s: 顶点s
     * @return bool: 是否添加边成功
    */
    bool addEdge(int v, int s);

    /*
     * @brief: 判断是否是邻居顶点
     * @param size_t @v: 顶点v
     * @param size_t @s: 顶点s
     * @return bool: 两个顶点是否是邻居
    */
    bool isNeighbor(int v, int s) const;

    /*
     * @brief: 返回无向图的顶点数
     * @return int:
    */
    int size() const;

    /*
     * @brief: DFS深度优先搜索
     * @param int @s: 起始顶点s
     * @return std::vector<int>: 返回以顶点s为起始的其他顶点的来时路
    */
    std::vector<int> DFS(int s);

    //TODO: 广度优先搜索
}; // !class UndirectedGraph

#endif // !__UNDIRECTEDGRAPH_H__
