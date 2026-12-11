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
#include <deque>

class Graph {
private:

    enum class Color {
        NO = -1, 
        RED = 0,
        BLACK = 1,
    }; //!enum class Color
    std::vector<Color> m_vertexColor;
    bool m_isTwoGraph = true;

    int m_Vcnt;      //顶点的数量
    std::vector<std::vector<int>> m_adj;       //内vector是存储邻接顶点的, 外vector是存储图的所有顶点
    std::vector<bool> m_visited;
    std::deque<int> m_queueBFS;
    int m_connectedGraphCnt;
    std::vector<std::vector<int>> m_connectedGraph;
    bool m_isCycle;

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

    /*
     * @brief: 起点s到所有其他连通顶点的最后路径的父顶点
     * @ int s: 起点
     * int* parentVertex: 索引顶点对应的父顶点.
    */
    void _lastPath_DFS(int s, int* parentVertex);

    /*
     * @brief: 根据 m_queueBFS队列, 广度优先搜索 计算顶点的父顶点
     * int* parentVertex: 索引顶点对应的父顶点.
    */
    void _lastPath_BFS(int* parentVertex);

    /*
     * @brief: 计算连通分量
    */
    void _connectedGraphHelper();

    /*
     * @brief: DFS判断是否是二分图
     * param int @v: 当前节点
    */
    void _is_twoGraph(int v);

public:
    Graph(int v) : m_Vcnt(v)
    {
        m_adj.resize(m_Vcnt);     //外vector的size
        m_visited.resize(m_Vcnt, false);
        m_connectedGraphCnt = 0;
        m_isCycle = false;
        m_vertexColor.resize(m_Vcnt, Color::NO);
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

    /*
     * @brief: 获取图的顶点数量
     * @return size_t: 顶点的数量
    */
    size_t vertex_cnt() const;

    /*
     * @brief: DFS 搜索起点s到终点d的路径
     * @int s: 起点
     * @int d: 终点
     * @return std::vector<int>: s-->d的路径
     * @note: vector[0] = -1 表示不连通
    */
    std::vector<int> path_DFS(int s, int d);

    /*
     * @brief: BFS 搜索起点s到终点d的路径(最短路径)
     * @int s: 起点
     * @int d: 终点
     * @return std::vector<int>: s-->d的路径
     * @note: vector[0] = -1 表示不连通
    */
    std::vector<int> path_BFS(int s, int d);

    /*
     * @brief: 获取连通分量的数目
    */
    size_t connectedGraph_cnt()
    {
        _connectedGraphHelper();
        return m_connectedGraphCnt;
    }

    /*
     * @brief: 获取具体连通分量
    */
    std::vector<std::vector<int>> connectedGraph()
    {
        _connectedGraphHelper();
        return m_connectedGraph;
    }

    /*
     * @brief: 是否是存在环
    */
    bool isCycle();

    bool is_twoGraph()
    {
        _reset_visited();
        for (int i = 0; i != m_Vcnt; ++i)
        {
            if (m_isTwoGraph == false)
            {
                break;
            }
            _is_twoGraph(i);
        }
        return m_isTwoGraph;
    }
}; //!class Graph

#endif // !__GRAPH_H__
