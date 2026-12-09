/***********************************************************************************************************************
* @file: union_find.cpp
* @brief: 并查集功能实现模块
* @date: 2026-12-09
* @update:
* @author: lightningLW
* @note: 只是学习
***********************************************************************************************************************/

#include "union_find.h"

Union_find::Union_find(int n)
{
    m_parent.resize(n);
    m_rank.resize(n, 0);
    m_componentCnt = n;         //初始化每个点自己是一个连通分量
    for (int i = 0; i != n; ++i)
    {
        m_parent[i] = i;
    }
}

int Union_find::find(int x)
{
    if (m_parent[x] != x)
    {
        m_parent[x] = find(m_parent[x]);        //路径压缩: 直接指向根
    }
    return m_parent[x];
}

bool Union_find::unite(int x, int y)
{
    int rootX = find(x);
    int rootY = find(y);

    if (rootX == rootY)
    {
        return false;       //已经连通, 合并失败
    }

    //按秩合并: 小树接到大树下面, 保持树平衡
    if (m_rank[x] < m_rank[y])
    {
        m_parent[rootX] = rootY;
    }
    else if (m_rank[x] > m_rank[y])
    {
        m_parent[rootY] = rootX;
    }
    else
    {
        m_parent[rootY] = rootX;
        ++m_rank[rootX];
    }

    --m_componentCnt;       //合并成功, 连接分量减1
    return true;
}

bool Union_find::isConntected(int x, int y)
{
    return find(x) == find(y);
}

int Union_find::getComponentCount() const
{
    return m_componentCnt;
}
