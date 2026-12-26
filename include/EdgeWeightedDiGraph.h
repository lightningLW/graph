/***********************************************************************************************************************
* @file: EdgeWeightedDiGraph.h
* @brief: 加权有向图的声明模块
* @date: 2026-12-25
* @update:
* @author: lightningLW
* @note:
***********************************************************************************************************************/

#ifndef __EDGEWEIGHTEDDIGRAPH_H__
#define __EDGEWEIGHTEDDIGRAPH_H__

#include <vector>
#include <queue>

//加权有向边
struct DiEdge {
    int m_beg;
    int m_end;
    double m_weight;
    DiEdge(int _beg = -1, int _end = -1, double _weight = 0.0) : m_beg(_beg), m_end(_end), m_weight(_weight){}

    //operator<
    bool operator<(const DiEdge& rParam) const
    {
        return m_weight < rParam.m_weight;
    }

    //operator>
    bool operator>(const DiEdge& rParam) const
    {
        return m_weight > rParam.m_weight;
    }

    //operator==
    bool operator==(const DiEdge& rParam) const
    {
        return m_beg == rParam.m_beg && m_end == rParam.m_end;
    }
}; //!struct DiEdge

class EdgeWeightedDiGraph {
private:
    int m_vertexCnt;                            //顶点总数
    std::vector<DiEdge> m_edges;                //图所有边集合
    std::vector<std::vector<DiEdge>> m_adj;     //顶点编号索引的邻接矩阵
    std::vector<std::vector<DiEdge>> m_inDegree;//顶点索引的入度边集合

    /*
     * @brief 广度优先搜索辅助函数
     * @param int @beg 以beg为起始点,深度优先搜索
     * @param std::vector<DiEdge>& @edgeTo 顶点索引的来时边
     * @param std::vector<bool>& @visited 标记索引顶点是否被访问过
     * @param std::vector<int>& @que 广度优先搜索时, 顶点的队列
     * @return std::vector<DiEdge> 从顶点编号为索引的来时的边
    */
    std::vector<DiEdge> _bfsHelper(int beg, std::vector<DiEdge>& edgeTo, std::vector<bool> visited, std::queue<int>& que) const;
public:
    /*
     * @brief 构造函数
     * @param int @vCnt 顶点数量
     * @return nothing
    */
    EdgeWeightedDiGraph(int vCnt = 0);

    /*
     * @brief 顶点总数
     * @return int
    */
    int vertexCnt() const;

    /*
     * @brief 边总数
     * @return int
    */
    int edgeCnt() const;

    /*
     * @brief 将边@e添加到图中
     * @param const DiEdge& @e 新边
     * @return nothing
     * @note 如果边不存在, 添加边; 如果边存在, 则更新边的权重
    */
    void addEdge(const DiEdge& e);

    /*
     * @brief 从顶点@beg 指出的边
     * @param int @beg 源点
     * @return std::vector<DiEdge>
    */
    std::vector<DiEdge> adj(int beg) const;

    /*
     * @brief: 图的所有边集合
     * @return std::vector<DiEdge>
    */
    std::vector<DiEdge> allEdges() const;

    /*
     * @brief @beg-->@end 是否可达
     * @param int @beg 源点
     * @param int @end 终点
     * return bool 可达返回true; 否则, 反之.
    */
    bool isArrive(int beg, int end) const;

    /*
     * @brief 求起点@s最短路径树
     * @param int @s 起点
     * @return std::vector<std::pair<double, int>> first: 到该顶点的最短路径; second:索引的顶点的来时路
    */
    std::vector<std::pair<double, int>> Dijkstra(int s) const;

    /*
     * @brief @beg-->@end 最短路径的权值
     * @param int @beg 源点
     * @param int @end 终点
     * return double
    */
    double SPvalue(int beg, int end) const;

    /*
     * @brief @beg-->@end 最短路径的具体路径
     * @param int @beg 源点
     * @param int @end 终点
     * return std::vector<int> beg --> end 的顶点
    */
    std::vector<int> SP(int beg, int end) const;

    /*
     * @brief 以顶点@beg广度优先搜索
     * @param int @beg 广度优先搜索的起点
     * @return std::vector<DiEdge> 索引的顶点来时边, 无法可达的顶点来时边DiEdge{-1, -1, 0.0}
    */
    std::vector<DiEdge> BFS(int beg) const;

}; //!class EdgeWeightedDiGraph

#endif // !__EDGEWEIGHTEDDIGRAPH_H__
