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
#include <set>
#include <queue>
#include <stack>

class DiGraph {
private:
    int m_vertexCnt;                        //顶点总数
    int m_edgeCnt;                          //边总数
    std::vector<std::vector<int>> m_adj;    //邻接矩阵
    std::vector<int> m_componentID;         //索引顶点对应的强连通分量的编号从0开始
    int m_componentCnt;                     // 强连通分量的总数

    /*
     * @brief: 深度优先搜索的辅助函数
     * @param int @v: 顶点v为起始顶点
     * @param std::vector<bool>& @visited: 是否被访问
     * @param std::vector<int>& @parent: 对应索引的来时路
     * @param std::vector<int>& @vertexSeq: 顶点序列, 根据前序/后序 
     * @param bool @isPre: 对应索引的来时路
     * @note: @parent出发顶点的父顶点为本身, 不可达顶点的父顶点标记为-1 
    */
    void _dfsHelper(int v, std::vector<bool>& visited, std::vector<int>& parent, std::vector<int>& vertexSeq, bool isPre = true) const;

    /*
     * @brief: 广度优先搜索的辅助函数
     * @param int @v: 顶点v为起始顶点
     * @param std::vector<bool>& @visited: 是否被访问
     * @param std::deque<int>& queHelper: 辅助队列, 未被访问且出度未处理
     * @param std::vector<int>& @parent: 对应索引的来时路
     * @note: @parent出发顶点的父顶点为本身, 不可达顶点的父顶点标记为-1 
    */
    void _bfsHelper(int v, std::vector<bool>& visited, std::deque<int>& queHelper, std::vector<int>& parent) const;

    /*
     * @brief: Kahn算法的辅助函数
     * @param std::vector<int>& @inDegree: 索引对应的顶点的入度
     * @param std::queue<int>& que_inDegree_0: 初始状态下, 入度为0的顶点队列
     * @param std::vector<int>& @result: 拓扑序列
    */
    void _topologicalSortKahnHelper(std::vector<int>& inDegree, std::queue<int>& que_inDegree_0, std::vector<int>& result) const;

    /*
     * @brief: 基于Kosaraju算法 强连通分量的辅助函数
    */
    void _StronglyConnectedComponentHelper_kosaraju();

    /*
     * @brief: 深度优先搜索的辅助函数, 永远确定强连通分量
     * @param int @v: 顶点v为起始顶点
     * @param std::vector<bool>& @visited: 是否被访问
    */
    void _dfsHelper_kosaraju(int v, std::vector<bool>& visited, int componentID);
public:
    /*
     * @brief: 构造函数
     * @param int @vertexCnt: 顶点数量
    */
    DiGraph(int vertexCnt = 0);
    ~DiGraph() = default;

    /*
     * @brief: 图的每一条边反转
     * @return DiGraph: 图的副本
    */
    DiGraph reverse() const;

    /*
     * @brief: 图顶点数量
    */
    int vertexSize() const;

    /*
     * @brief: 图的边数量
    */
    int edgeSize() const;

    /*
     * @brief: 判断顶点是否可达
     * @param int @v: 顶点
     * @return bool
    */
    bool isArrive(int v) const;

    /*
     * @brief: 判断是否是有向无环图
     * return bool: true: 有向无环图; false: 存在环
    */
    bool isDAG() const;

    /*
     * @brief: 获取指定顶点的邻接顶点(出度)
     * @param int @v: 顶点
     * @return std::vector<int>:
    */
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
     * @brief: 以顶点@v为起始点, 深度优先搜索; 从顶点v出发的所有可达顶点
     * @param int @v: 起始点
     * @return std::vector<int>: 索引所对应的父顶点
     * @note: 出发顶点的父顶点为本身, 不可达顶点的父顶点标记为-1 
    */
    std::vector<int> DFS(int v) const;
    
    /*
     * @brief: 集合中顶点都可达的顶点集合
     * @param const std::set<int > @vertexs: 顶点集合
     * @return std::set<int>: 可达顶点集合
    */
    std::set<int> DFS(const std::set<int>& vertexs) const;

    /*
     * @brief: 以顶点@v为起始点, 广度优先搜索; 从顶点v出发的所有可达顶点
     * @param int @v: 起始点
     * @return std::vector<int>: 索引所对应的父顶点
     * @note: 出发顶点的父顶点为本身, 不可达顶点的父顶点标记为-1 
    */
    std::vector<int> BFS(int v) const;

    /*
     * @brief: v-->w的顶点路径
     * @param int @v: 起始点
     * @param int @w: 终点
     * @return std::deque<int>: v-->w的顶点路径队列
    */
    std::deque<int> path_DFS(int v, int w) const;

    /*
     * @brief: 获取深度优先搜索下的顶点序列 ---- 前序
     * @return std::vector<int>: 返回结果
    */
    std::vector<int> DepthFirstSearch_pre() const;

    /*
     * @brief: 获取深度优先搜索下的顶点序列 ---- 后序
     * @return std::vector<int>: 返回结果
    */
    std::vector<int> DepthFirstSearch_post() const;

    /*
     * @brief: 获取深度优先搜索下的顶点序列 ---- 逆后序
     * @return std::vector<int>: 返回结果
     * @note: 逆后序即为topological序列
    */
    std::vector<int> DepthFirstSearch_reversePost() const;

    /*
     * @brief: Kahn算法: 广度优先搜索思想 获取拓扑序列
     * @return std::vector<int>: 拓扑序列
     * @note: 如果存在环, return empty vector
    */
    std::vector<int> topologicalSortKahn() const;

    /*
     * @brief: v 是否可达 w (深度优先搜索判断)
     * @param int @v: 源点
     * @param int @u: 终点
     * @return bool: 返回是否v可达w
    */
    bool reachable(int v, int u) const;

    /*
     * @brief: 判断顶点@v 和 顶点 @w 是否在同一个强连通分量中
     * @param int @v: 顶点v
     * @param int @w: 顶点w
     * @return bool: true在一个强连通分量中; false 反之.
    */
    bool stronglyConnected(int v, int w) const;

    /*
     * @brief: 获取强连通分量的总数
     * return int: 
    */
    int stronglyConnectedCnt();

    /*
     * @brief: 获取每个顶点的强连通分量的ID(0, 1, ...)
     * @return std::vector<int>: 索引顶点对应的值即为SCC编号
    */
    std::vector<int> ComponentID();

    /*
     * @brief: 顶点@v 所在的强连通分量的编号
     * @return int: 强连通分量编号
    */
    int stronglyConnectedID(int v);

    //TODO: Trajan算法 强连通

};   //!class DiGraph
#endif // !__DIGRAPH_H__
