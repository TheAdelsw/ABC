#ifdef _WIN32
#include <windows.h>
#endif


#include <iostream>
#include <iomanip>
#include <vector>
#include <random>
#include <chrono>
#include <string>

#include "unionfind.h"
#include "disjoint_sets.h"
#include "menu.h"

using Clock = std::chrono::steady_clock;

// 一次测试操作 type 0 表示合并 type 1 表示查询两个元素是否连通
struct Operation
{
    int type;
    int a;
    int b;
};

// 生成固定种子的随机操作序列 保证四种并查集模式面对完全相同的数据
std::vector<Operation> GenerateOperations(int n, int count, int unionPercent, unsigned seed)
{
    std::mt19937 rng(seed);         //随机数引擎和种子  rng()返回32位无符号整数
    std::uniform_int_distribution<int> dist(0, n - 1);  //将种子生成的数均匀映射到该范围内

    std::vector<Operation> ops;
    ops.reserve(count);
    for (int i = 0; i < count; ++i)
    {
        int a = dist(rng);
        int b = dist(rng);
        int type = (static_cast<int>(rng() % 100) < unionPercent) ? 0 : 1;
        ops.push_back(Operation{type, a, b});
    }
    return ops;
}

// 在给定的不相交集合结构上执行操作序列并计时 返回耗时 毫秒
// 使用模板，使 UnionFind、LinkedListDSU、HashDSU 可以共用同一套测试代码
// checksum 记录返回值为 true 的次数 用来校验不同实现的执行结果是否一致
template <typename DSU>
static double RunOperations(DSU& uf, const std::vector<Operation>& ops, long long& checksum)
{
    checksum = 0;

    auto start = Clock::now();
    for (const Operation& op : ops)
    {
        if (op.type == 0)
            checksum += (uf.UniteRoot(op.a, op.b) ? 1 : 0);
        else
            checksum += (uf.Connected(op.a, op.b) ? 1 : 0);
    }
    auto end = Clock::now();

    return std::chrono::duration<double, std::milli>(end - start).count();
}

// 测试1 不同规模集合 + 固定比例的合并/查询混合操作
void RunScaleTest()
{
    std::cout << "\n================ 测试1：不同规模随机操作（合并 50% / 查询 50%） ================\n";

    // 朴素模式没有优化 树可能退化得很深，耗时随规模增长很快，
    // 因此操作数取值适中 避免运行时间过长
    const int OP_COUNT = 100000;
    const int sizes[] = {1000, 10000, 100000};

    std::cout << "单位：ms\n";
    std::cout << std::left
              << std::setw(10) << "规模n"
              << std::setw(14) << "朴素"
              << std::setw(14) << "仅路径压缩   "
              << std::setw(14) << "仅按秩合并   "
              << std::setw(14) << "双优化   "
              << "结果校验" << '\n';

    for (int n : sizes)
    {
        std::vector<Operation> ops = GenerateOperations(n, OP_COUNT, 50, 1000u + n);    //u字面量后缀

        // 每轮测试分别创建四个独立的并查集实例
        UnionFind uf1(n, false, false); // 朴素无优化
        UnionFind uf2(n, true, false);  // 仅路径压缩
        UnionFind uf3(n, false, true);  // 仅按秩合并
        UnionFind uf4(n, true, true);   // 路径压缩 + 按秩合并

        long long c1 = 0, c2 = 0, c3 = 0, c4 = 0;
        double t1 = RunOperations(uf1, ops, c1);
        double t2 = RunOperations(uf2, ops, c2);
        double t3 = RunOperations(uf3, ops, c3);
        double t4 = RunOperations(uf4, ops, c4);

        bool same = (c1 == c2) && (c2 == c3) && (c3 == c4);

        std::cout << std::left << std::fixed << std::setprecision(3)
                  << std::setw(10) << n
                  << std::setw(14) << t1
                  << std::setw(14) << t2
                  << std::setw(14) << t3
                  << std::setw(14) << t4
                  << (same ? "一致" : "不一致") << '\n';
    }
}

// 测试2 同一规模下 不同合并/查询比例对性能的影响
void RunMixTest()
{
    std::cout << "\n================ 测试2：不同操作比例（n = 10000，总操作 50000 次） ================\n";

    const int n = 10000;
    const int OP_COUNT = 50000;
    const int unionPercents[] = {90, 50, 10};

    std::cout << "单位：ms\n";
    std::cout << std::left
              << std::setw(12) << "合并比例 "
              << std::setw(14) << "朴素"
              << std::setw(14) << "仅路径压缩   "
              << std::setw(14) << "仅按秩合并   "
              << std::setw(14) << "双优化   "
              << "结果校验" << '\n';

    for (int percent : unionPercents)
    {
        std::vector<Operation> ops = GenerateOperations(n, OP_COUNT, percent, 2000u + percent);

        UnionFind uf1(n, false, false);
        UnionFind uf2(n, true, false);
        UnionFind uf3(n, false, true);
        UnionFind uf4(n, true, true);

        long long c1 = 0, c2 = 0, c3 = 0, c4 = 0;
        double t1 = RunOperations(uf1, ops, c1);
        double t2 = RunOperations(uf2, ops, c2);
        double t3 = RunOperations(uf3, ops, c3);
        double t4 = RunOperations(uf4, ops, c4);

        bool same = (c1 == c2) && (c2 == c3) && (c3 == c4);

        std::string ratio = std::to_string(percent) + "%";
        std::cout << std::left << std::fixed << std::setprecision(3)
                  << std::setw(12) << ratio
                  << std::setw(14) << t1
                  << std::setw(14) << t2
                  << std::setw(14) << t3
                  << std::setw(14) << t4
                  << (same ? "一致" : "不一致") << '\n';
    }
}

// 构造一条长度为 n 的链 然后反复查找链尾节点 返回查找耗时（毫秒）
// root 返回最终 0 号节点所属集合的根
static double RunChainCase(UnionFind& uf, int n, int queryCount, int& root)
{
    for (int i = 0; i + 1 < n; ++i)
        uf.UniteRoot(i + 1, i); // 无优化/仅压缩时形成 0 -> 1 -> ... -> n-1 的链

    long long sum = 0;
    auto start = Clock::now();
    for (int i = 0; i < queryCount; ++i)
        sum += uf.FindRoot(0);
    auto end = Clock::now();

    root = static_cast<int>(sum / queryCount); // 每次查询返回同一个根
    return std::chrono::duration<double, std::milli>(end - start).count();
}

// 测试3：退化数据 展示无优化时单次查找 O(n) 与优化后的差距
void RunChainTest()
{
    const int n = 10000;
    const int QUERY_COUNT = 50000;

    std::cout << "\n================ 测试3：链式退化数据（n = " << n
              << "，构造长链后连续查找 " << QUERY_COUNT << " 次） ================\n";

    UnionFind uf1(n, false, false);
    UnionFind uf2(n, true, false);
    UnionFind uf3(n, false, true);
    UnionFind uf4(n, true, true);

    int r1 = -1, r2 = -1, r3 = -1, r4 = -1;
    double t1 = RunChainCase(uf1, n, QUERY_COUNT, r1);
    double t2 = RunChainCase(uf2, n, QUERY_COUNT, r2);
    double t3 = RunChainCase(uf3, n, QUERY_COUNT, r3);
    double t4 = RunChainCase(uf4, n, QUERY_COUNT, r4);

    std::cout << "单位：ms\n";
    std::cout << std::left << std::fixed << std::setprecision(3)
              << std::setw(16) << "朴素" << std::setw(12) << t1 << "ms\n"
              << std::setw(16) << "仅路径压缩" << std::setw(12) << t2 << "ms\n"
              << std::setw(16) << "仅按秩合并" << std::setw(12) << t3 << "ms\n"
              << std::setw(16) << "双优化" << std::setw(12) << t4 << "ms\n";

    // 不同合并策略选出的根可能不同 但 0 与 n-1 都应在同一集合中
    std::cout << "最终根节点: " << r1 << ", " << r2 << ", " << r3 << ", " << r4 << '\n';
    std::cout << "0 与 " << (n - 1) << " 连通: "
              << (uf1.Connected(0, n - 1) ? "是" : "否") << ", "
              << (uf2.Connected(0, n - 1) ? "是" : "否") << ", "
              << (uf3.Connected(0, n - 1) ? "是" : "否") << ", "
              << (uf4.Connected(0, n - 1) ? "是" : "否") << '\n';
}

// 测试4 并查集（双优化）与链表实现 哈希表实现的性能对比
void RunCompareTest()
{
    std::cout << "\n================ 测试4：并查集与链表、哈希表对比（合并 50% / 查询 50%） ================\n";

    const int OP_COUNT = 100000;
    const int sizes[] = {10000, 30000, 50000};

    std::cout << "单位：ms\n";
    std::cout << std::left
              << std::setw(10) << "规模n"
              << std::setw(18) << "并查集(双优化)   "
              << std::setw(18) << "链表实现   "
              << std::setw(18) << "哈希表实现   "
              << "结果校验" << '\n';

    for (int n : sizes)
    {
        std::vector<Operation> ops = GenerateOperations(n, OP_COUNT, 50, 3000u + n);

        // 三种实现分别创建独立实例，执行完全相同的操作序列
        UnionFind uf(n, true, true);     // 双优化并查集
        LinkedListDSU linked(n);         // 链表实现
        HashDSU hash(n);                 // 哈希表实现

        long long c1 = 0, c2 = 0, c3 = 0;
        double t1 = RunOperations(uf, ops, c1);
        double t2 = RunOperations(linked, ops, c2);
        double t3 = RunOperations(hash, ops, c3);

        bool same = (c1 == c2) && (c2 == c3);

        std::cout << std::left << std::fixed << std::setprecision(3)
                  << std::setw(10) << n
                  << std::setw(18) << t1
                  << std::setw(18) << t2
                  << std::setw(18) << t3
                  << (same ? "一致" : "不一致") << '\n';
    }
}

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);   //编码设置UTF8
#endif

    Menu menu;
    menu.Run();
    return 0;
}
