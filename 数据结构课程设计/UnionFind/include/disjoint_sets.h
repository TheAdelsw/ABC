#pragma once

#include <list>
#include <unordered_map>
#include <vector>

// 用于性能对比的两种不相交集合实现 接口与 UnionFind 保持一致 
// UniteRoot(a, b) 合并 Connected(a, b) 判断是否属于同一集合 FindRoot(x) 返回根 即代表元

// 链表实现 
// 每个集合用一条 std::list 保存全部成员 合并时把较小集合的成员的代表指针改为较大集合，并把两条链表拼接起来。
class LinkedListDSU
{
public:
    explicit LinkedListDSU(int n);

    int FindRoot(int x);
    bool UniteRoot(int a, int b);
    bool Connected(int a, int b);

private:
    struct Set
    {
        std::list<int> members;
    };

    std::list<Set> pool;      // 所有集合对象 std::list 保证元素地址稳定
    std::vector<Set*> owner;  // owner[i] 表示元素 i 当前所属的集合
};

// 哈希表实现：
// label 记录每个元素所属集合的代表元；
// members 记录每个代表元对应的集合成员列表。
// 合并时把小集合所有元素在 label 中的值改成大集合的代表元。
class HashDSU
{
public:
    explicit HashDSU(int n);

    int FindRoot(int x);
    bool UniteRoot(int a, int b);
    bool Connected(int a, int b);

private:
    std::unordered_map<int, int> label;                // 元素 -> 所属集合代表元
    std::unordered_map<int, std::vector<int>> members; // 代表元 -> 集合成员
};
