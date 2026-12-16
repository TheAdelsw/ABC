#include "disjoint_sets.h"

#include <utility>

// 链表实现的并查集

LinkedListDSU::LinkedListDSU(int n)
{
    owner.resize(n);

    for (int i = 0; i < n; ++i)
    {
        pool.emplace_back();                    // 在链表尾部创建一个新集合
        pool.back().members.push_back(i);       // 该集合初始只包含元素 i
        owner[i] = &pool.back();                // 记录元素 i 所属集合的地址
    }
}

int LinkedListDSU::FindRoot(int x)
{
    // 每个集合的链表头元素作为代表元
    return owner[x]->members.front();
}

bool LinkedListDSU::UniteRoot(int a, int b)
{
    Set* sa = owner[a];
    Set* sb = owner[b];

    if (sa == sb)
        return false;

    // 按集合大小合并 保证每次只需修改较小集合的成员
    if (sa->members.size() < sb->members.size())
        std::swap(sa, sb);

    // 小集合中的每个元素的所属集合改为大集合
    for (std::list<int>::iterator it = sb->members.begin(); it != sb->members.end(); ++it)
    {
        owner[*it] = sa;
    }

    // 把两个链表 O(1) 拼接起来
    sa->members.splice(sa->members.end(), sb->members); //将sb->members这个链表转移到sa end()之前
    return true;
}

bool LinkedListDSU::Connected(int a, int b)
{
    return owner[a] == owner[b];
}

//哈希表实现的并查集

HashDSU::HashDSU(int n)
{
    label.reserve(n * 2);       //桶的初始化
    members.reserve(n * 2);

    for (int i = 0; i < n; ++i)
    {
        label[i] = i;               // 初始每个元素自成一个集合
        members[i].push_back(i);
    }
}

int HashDSU::FindRoot(int x)
{
    return label[x];
}

bool HashDSU::UniteRoot(int a, int b)
{
    int ra = label[a];
    int rb = label[b];

    if (ra == rb)
        return false;

    // 按集合大小合并
    if (members[ra].size() < members[rb].size())
        std::swap(ra, rb);

    // 修改较小集合中每个元素的哈希表映射
    std::vector<int>& small = members[rb];
    std::vector<int>& big = members[ra];

    for (int x : small)
    {
        label[x] = ra;
    }

    big.insert(big.end(), small.begin(), small.end());
    members.erase(rb);      //删除rb代表元
    return true;
}

bool HashDSU::Connected(int a, int b)
{
    return label[a] == label[b];
}
