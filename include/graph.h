/***********************************************************************************************************************
* @file: graph.h
* @brief: 无向无权图的功能模块
* @date: 2026-12-02
* @update:
* @author: lightningLW
* @note: 基本简单的实现
***********************************************************************************************************************/

#ifndef __GRAPH_H__
#define __GRAPH_H__

#include <iostream>
#include <vector>

class Graph {
private:
    int m_Vcnt;      //顶点的数量
    std::vector<std::vector<int>> m_adj;       //内vector是存储邻接顶点的, 外vector是存储图的所有顶点
    std::vector<bool> m_visited;
    /*
     * @brief: 深度优先搜索
     * @int s: 起点
    */
    void _DFS(int s);

    /*
     * @brief: 重置m_visited数组 为 false
    */
    void _reset_visited()
    {
        for (auto elem : m_visited)
        {
            elem = false;
        }
    }

public:
    Graph(int v) : m_Vcnt(v)
    {
        m_adj.resize(m_Vcnt);     //外vector的size
        m_visited.resize(m_Vcnt, false);

    }
    ~Graph() = default;
    /*
     * @brief: 添加边u-w
     * @u: 顶点u
     * @w: 顶点w
     * @return bool: 添加边u-w, 是否成功
    */
    bool add_edge(int u, int w);

    /*
     * @brief: 删除边u-w
     * @u: 顶点u
     * @w: 顶点w
     * @return bool: 删除边u-w, 是否成功
    */
    bool remove_edge(int u, int w);

    /*
     *@brief: 打印所有顶点的邻接顶点
    */
    void print_graph() const;

    /*
     * @brief: 获取指定顶点v的所有邻接顶点 vector<int>
     * @v: 顶点编号
     * @return std::vector<int>&
    */
    const std::vector<int>& get_neighbors(int v) const;

    /*
     * @brief: 判断两个顶点是否相邻
     * @int u: 顶点u
     * @int w: 顶点w
     * @return bool: 判断是否相邻
    */
    bool is_neighbor(int u, int w) const;

    /*
     * @brief: 深度优先搜索
     * @int s: 起点
    */
    void DFS(int s)
    {
        _reset_visited();
        _DFS(s);
    }
}; //!class Graph

#endif // !__GRAPH_H__
