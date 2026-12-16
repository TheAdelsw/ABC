#pragma once

#include <vector>

// 暴力参照实现：用 belong 数组直接记录每个元素所属的集合编号，
// 不做任何优化，逻辑简单，作为正确性对拍的标准答案。
class BruteForceDSU
{
public:
    explicit BruteForceDSU(int n);

    int FindRoot(int x);
    bool UniteRoot(int a, int b);
    bool Connected(int a, int b);

private:
    std::vector<int> belong;
};

// 正确性对拍入口：
// 使用固定随机种子生成多组小规模随机操作，逐条比较 UnionFind 四种模式、
// 链表实现、哈希表实现与暴力参照实现的返回值，并检查最终集合划分是否一致。
// 全部通过返回 true，发现不一致返回 false 并打印失败信息。
bool RunCrossCheck();
