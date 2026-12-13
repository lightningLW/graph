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
#include <deque>

class UndirectedGraph {
private:
    int m_VertexCnt;                            //顶点数量
    std::vector<std::vector<int>> m_adj;        //邻接矩阵
    std::vector<bool> m_visited;                //是否被访问
    std::vector<int> m_vertexParent_DFS;        //当以某个顶点深度优先搜索时, 连通分量中的顶点的父顶点(来时路)
    std::vector<int> m_vertexParent_BFS;        //当以某个顶点广度优先搜索时, 连通分量中的顶点的父顶点(来时路)
    std::vector<int> m_twoGraphHelper;          //基于广度优先搜索, 辅助判断是否是二分图 0为染色; -1/1是两种染色状态.
    bool m_isTwoGraph;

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

    /*
     * @brief: 重置m_vertexParent_BFS为初始状态
    */
    void _reset_vertexParent_BFS();

    /*
     * @brief: 广度优先搜索 协助
     * @param int @s: 广度优先搜索的起始顶点
     * @param std::deque<int>& @vertex_que: 待处理顶点的队列
     * @return std::vector<int>: 返回以顶点s为起始的其他顶点的来时路
    */
    std::vector<int> _bfsHelper(int s, std::deque<int>& vertex_que);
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
     * @brief: 判断两个顶点是否连通
     * @param int @b: 顶点b
     * @param int @e: 顶点e
     * @return bool: 是否连通
    */
    bool isConntected(int b, int e);

    /*
     * @brief: 获取指定顶点的邻接矩阵
     * @param int @v: 顶点v
     * @return std::vector<int>:
    */
    std::vector<int> neighbor(int v) const;

    /*
     * @brief: 删除指定边
     * @param int @b: 边的一端b
     * @param int @e: 边的一端e
     * @return bool: 是否删除成功
    */
    bool removeEdge(int b, int e);

    /*
     * @brief: DFS深度优先搜索
     * @param int @s: 起始顶点s
     * @return std::vector<int>: 返回以顶点s为起始的其他顶点的来时路
    */
    std::vector<int> DFS(int s);

    /*
     * @brief: 连通分量
     * @return std::vector<std::vector<int>>: 外vector.size() 几个连通分量; 内vector具体连通分量的顶点
    */
    std::vector<std::vector<int>> getConntected();

    /*
     * @brief: 路径 顶点s->顶点e
     * @param int @s: 顶点s
     * @param int @e: 顶点e
     * @return std::deque<int>: 具体路径
    */
    std::deque<int> path_DFS(int s, int v);

    //TODO: 判定环(ignore)
    /*
     * @brief: 是否存在环
    */
    // bool isCycle();

    /*
     * @brief: BFS广度优先搜索
     * @param int @s: 起始顶点s
     * @return std::vector<int>: 返回以顶点s为起始的其他顶点的来时路
    */
    std::vector<int> BFS(int s);

    /*
     * @brief: 路径 顶点s->顶点e
     * @param int @s: 顶点s
     * @param int @e: 顶点e
     * @return std::deque<int>: 具体路径
    */
    std::deque<int> path_BFS(int s, int v);

    bool isTwoGraph();

}; // !class UndirectedGraph

#endif // !__UNDIRECTEDGRAPH_H__
