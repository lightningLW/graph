/***********************************************************************************************************************
* @file: union_find.h
* @brief: 并查集功能模块
* @date: 2026-12-09
* @update:
* @author: lightningLW
* @note: 只是学习
***********************************************************************************************************************/

#ifndef __UNION_FIND_H__
#define __UNION_FIND_H__

#include <vector>

class Union_find {
private:
    std::vector<int> m_parent;            //父节点数组
    std::vector<int> m_rank;              //秩(树的高度), 用于按秩合并优化?????
    int m_componentCnt;                   //连通分量总数

public:
    /*
     * @brief: 构造函数
     * @param: int @n n个顶点
    */
    Union_find(int n);

    ~Union_find() = default;

    /*
     * @brief: 查找根节点 + 路径压缩
     * @param int @x: 当前节点
     * @return int: 当前节点@x的根节点
    */
    int find(int x);

    /*
     * @brief: 合并两个集合
     * @param int @x: 顶点x
     * @param int @y: 顶点y
     * @return bool: 返回true表示成功合并; 返回false表示已在同一集合. 
    */
    bool unite(int x, int y);

    /*
     * @brief: 判断两个顶点是否连通(是否在同一个连通分量)
     * @param int @x: 顶点x
     * @param int @y: 顶点y
     * @return bool: true or false
    */
    bool isConntected(int x, int y);

    /*
     * @brief: 连通分量总数
     * @return int: int
    */
    int getComponentCount() const;
}; //!class Union_find

#endif // !__UNION_FIND_H__
