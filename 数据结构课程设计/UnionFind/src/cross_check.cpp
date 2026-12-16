#include "cross_check.h"
#include "unionfind.h"
#include "disjoint_sets.h"

#include <iostream>
#include <map>
#include <random>
#include <string>

// ==================== BruteForceDSU ====================

BruteForceDSU::BruteForceDSU(int n) : belong(n)
{
    for (int i = 0; i < n; ++i)
    {
        belong[i] = i;
    }
}

int BruteForceDSU::FindRoot(int x)
{
    return belong[x];
}

bool BruteForceDSU::Connected(int a, int b)
{
    return belong[a] == belong[b];
}

bool BruteForceDSU::UniteRoot(int a, int b)
{
    if (belong[a] == belong[b])
        return false;

    // 把 b 所在集合的所有元素改成 a 所在集合的编号
    int oldLabel = belong[b];
    int newLabel = belong[a];
    for (std::size_t i = 0; i < belong.size(); ++i)
    {
        if (belong[i] == oldLabel)
            belong[i] = newLabel;
    }
    return true;
}

// ==================== 对拍测试 ====================

// 在同一个随机操作序列上比较被测结构与暴力实现
template <typename DSU>
static bool VerifyCase(DSU& dsu, int n, int opCount, unsigned seed, const std::string& name)
{
    BruteForceDSU brute(n);
    std::mt19937 rng(seed);
    std::uniform_int_distribution<int> dist(0, n - 1);

    for (int step = 0; step < opCount; ++step)
    {
        int a = dist(rng);
        int b = dist(rng);
        bool isUnion = (rng() % 2 == 0);

        if (isUnion)
        {
            bool expected = brute.UniteRoot(a, b);
            bool actual = dsu.UniteRoot(a, b);

            if (expected != actual)
            {
                std::cout << "[对拍失败] " << name
                          << " 种子=" << seed
                          << " 第" << step << "步 Unite(" << a << ", " << b << ") "
                          << "期望=" << expected << " 实际=" << actual << '\n';
                return false;
            }
        }
        else
        {
            bool expected = brute.Connected(a, b);
            bool actual = dsu.Connected(a, b);

            if (expected != actual)
            {
                std::cout << "[对拍失败] " << name
                          << " 种子=" << seed
                          << " 第" << step << "步 Connected(" << a << ", " << b << ") "
                          << "期望=" << expected << " 实际=" << actual << '\n';
                return false;
            }

            // 检查被测结构返回的根节点确实和 a 属于同一个集合
            int root = dsu.FindRoot(a);
            if (root < 0 || root >= n || brute.FindRoot(root) != brute.FindRoot(a))
            {
                std::cout << "[对拍失败] " << name
                          << " 种子=" << seed
                          << " 第" << step << "步 FindRoot(" << a << ") 返回 " << root
                          << "，不属于该元素所在的集合\n";
                return false;
            }
        }
    }

    // 操作结束后 检查两边得到的集合划分是否完全一致
    // 不同实现的根节点编号可以不同 因此建立 暴力集合编号 <-> 被测根编号 的双向映射
    std::map<int, int> bruteToDsu;
    std::map<int, int> dsuToBrute;

    for (int i = 0; i < n; ++i)
    {
        int br = brute.FindRoot(i);     //暴力查找的根
        int dr = dsu.FindRoot(i);       //其他DSU查找的根

        if (dr < 0 || dr >= n)
        {
            std::cout << "[对拍失败] " << name
                      << " 种子=" << seed
                      << " 元素 " << i << " 的根节点越界: " << dr << '\n';
            return false;
        }

        std::map<int, int>::iterator bit = bruteToDsu.find(br);
        if (bit == bruteToDsu.end())
            bruteToDsu[br] = dr;
        else if (bit->second != dr)
        {
            std::cout << "[对拍失败] " << name
                      << " 种子=" << seed
                      << " 最终集合划分不一致（元素 " << i << "）\n";
            return false;
        }

        std::map<int, int>::iterator dit = dsuToBrute.find(dr);
        if (dit == dsuToBrute.end())
            dsuToBrute[dr] = br;
        else if (dit->second != br)
        {
            std::cout << "[对拍失败] " << name
                      << " 种子=" << seed
                      << " 最终集合划分不一致（元素 " << i << "）\n";
            return false;
        }
    }

    return true;
}

bool RunCrossCheck()
{
    std::cout << "\n========== 正确性对拍验证 ==========\n";
    std::cout << "原理：用 belong 数组的暴力实现作为标准答案，"
                 "对同一组随机操作逐条比较返回值和最终集合划分。\n";

    const int ROUNDS_PER_MODE = 100;     // 每种并查集模式测试的随机轮数
    const int COMPARE_ROUNDS = 30;       // 链表 哈希表各自测试的轮数
    const int MAX_N = 200;               // 小规模 便于暴力实现快速运行
    const int MIN_OPS = 50;
    const int MAX_OPS = 300;

    std::mt19937 sizeRng(20261216u);
    std::uniform_int_distribution<int> nDist(1, MAX_N);
    std::uniform_int_distribution<int> opDist(MIN_OPS, MAX_OPS);

    int totalCases = 0;

    const char* modeNames[] = {
        "并查集-朴素",
        "并查集-仅路径压缩",
        "并查集-仅按秩合并",
        "并查集-双优化"
    };

    // 1 测试 UnionFind 的四种优化组合
    for (int mode = 0; mode < 4; ++mode)
    {
        bool usePc = (mode == 1 || mode == 3);
        bool useRank = (mode == 2 || mode == 3);

        for (int round = 0; round < ROUNDS_PER_MODE; ++round)
        {
            int n = nDist(sizeRng);
            int opCount = opDist(sizeRng);
            unsigned seed = 50000u + static_cast<unsigned>(mode) * 1000u + static_cast<unsigned>(round);

            UnionFind uf(n, usePc, useRank);
            if (!VerifyCase(uf, n, opCount, seed, modeNames[mode]))
                return false;

            ++totalCases;
        }
    }

    // 2 测试链表实现和哈希表实现
    // 每轮链表与哈希表使用相同的 n 操作数和种子 即面对完全相同的操作序列
    for (int round = 0; round < COMPARE_ROUNDS; ++round)
    {
        int n = nDist(sizeRng);
        int opCount = opDist(sizeRng);
        unsigned seed = 70000u + static_cast<unsigned>(round);

        LinkedListDSU linked(n);
        if (!VerifyCase(linked, n, opCount, seed, "链表实现"))
            return false;
        ++totalCases;

        HashDSU hash(n);
        if (!VerifyCase(hash, n, opCount, seed, "哈希表实现"))
            return false;
        ++totalCases;
    }

    std::cout << "对拍完成：共测试 " << totalCases << " 组随机数据，全部通过。\n";
    return true;
}
