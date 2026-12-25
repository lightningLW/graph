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

//加权有向边
struct DiEdge {
    int m_beg;
    int m_end;
    double m_weight;
    DiEdge(int _beg, int _end, double _weight) : m_beg(_beg), m_end(_end), m_weight(_weight){}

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
    //TODO: 是否可达
    bool isArrive(int beg, int end) const;

    /*
     * @brief @beg-->@end 最短路径的权值
     * @param int @beg 源点
     * @param int @end 终点
     * return double
    */
    //TODO: 最短路径权值
    double SPvalue(int beg, int end) const;

    /*
     * @brief @beg-->@end 最短路径的具体路径
     * @param int @beg 源点
     * @param int @end 终点
     * return std::vector<DiEdge>
    */
    //TODO: 最短路径的路径
    std::vector<DiEdge> SP(int beg, int end) const;

}; //!class EdgeWeightedDiGraph

#endif // !__EDGEWEIGHTEDDIGRAPH_H__
