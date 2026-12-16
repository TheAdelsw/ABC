#include "menu.h"
#include "cross_check.h"

#include <iostream>

// 性能测试函数实现在 main.cpp 中
void RunScaleTest();
void RunMixTest();
void RunChainTest();
void RunCompareTest();

// ==================== 输入与菜单显示 ====================

bool Menu::ReadInt(const char* prompt, int& value)
{
    std::cout << prompt;
    if (!(std::cin >> value))
    {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "输入无效，请输入整数。\n";
        return false;
    }
    return true;
}

void Menu::ShowMenu()
{
    std::cout << "\n---------------- 主菜单 ----------------\n"
              << "1. 初始化并查集\n"
              << "2. 合并两个集合\n"
              << "3. 查询两个元素是否连通\n"
              << "4. 查找根节点\n"
              << "5. 查询所在集合大小\n"
              << "6. 打印 parent 数组和所有集合\n"
              << "7. 正确性验证（内置样例演示 / 暴力对拍）\n"
              << "8. 运行性能测试（测试1~4）\n"
              << "0. 退出\n"
              << "----------------------------------------\n";
}

// ==================== 主菜单功能 ====================

void Menu::InitUnionFind()
{
    int newN = 0;
    int mode = 0;

    if (!ReadInt("请输入元素个数 n: ", newN))
        return;
    if (newN <= 0)
    {
        std::cout << "[Error] n 必须大于 0\n";
        return;
    }

    if (!ReadInt("选择模式(1.朴素 2.仅路径压缩 3.仅按秩合并 4.双优化): ", mode))
        return;
    if (mode < 1 || mode > 4)
    {
        std::cout << "[Error] 模式只能是 1~4\n";
        return;
    }

    bool usePc = (mode == 2 || mode == 4);
    bool useRank = (mode == 3 || mode == 4);
    uf = UnionFind(newN, usePc, useRank);
    n = newN;
    std::cout << "初始化成功：n = " << n << "，模式 " << mode << "\n";
}

void Menu::DoUnite()
{
    int a = 0, b = 0;
    std::cout << "请输入两个元素 a b: ";
    if (!(std::cin >> a >> b))
    {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "输入无效，请输入两个整数。\n";
        return;
    }
    if (a < 0 || a >= n || b < 0 || b >= n)
    {
        std::cout << "[Error] 数值越界，元素范围 0~" << (n - 1) << "\n";
        return;
    }

    bool merged = uf.UniteRoot(a, b);
    if (merged)
        std::cout << "合并成功，当前集合个数: " << uf.Count() << "\n";
    else
        std::cout << "元素 " << a << " 和 " << b << " 已在同一集合，无需合并\n";
}

void Menu::DoConnected()
{
    int a = 0, b = 0;
    std::cout << "请输入要查询的两个元素 a b: ";
    if (!(std::cin >> a >> b))
    {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "输入无效，请输入两个整数。\n";
        return;
    }
    if (a < 0 || a >= n || b < 0 || b >= n)
    {
        std::cout << "[Error] 数值越界，元素范围 0~" << (n - 1) << "\n";
        return;
    }

    std::cout << a << " 和 " << b << (uf.Connected(a, b) ? " 连通" : " 不连通") << "\n";
}

void Menu::DoFindRoot()
{
    int x = 0;
    if (!ReadInt("请输入要查找的元素 x: ", x))
        return;
    if (x < 0 || x >= n)
    {
        std::cout << "[Error] 数值越界，元素范围 0~" << (n - 1) << "\n";
        return;
    }

    std::cout << "元素 " << x << " 所在集合的根节点: " << uf.FindRoot(x) << "\n";
}

void Menu::DoSetSize()
{
    int x = 0;
    if (!ReadInt("请输入要查询集合大小的元素 x: ", x))
        return;
    if (x < 0 || x >= n)
    {
        std::cout << "[Error] 数值越界，元素范围 0~" << (n - 1) << "\n";
        return;
    }

    std::cout << "元素 " << x << " 所在集合的大小: " << uf.SetSize(x) << "\n";
}

void Menu::DoPrint()
{
    std::cout << "\nparent 数组：\n";
    uf.PrintParent();
    std::cout << "\n集合划分：\n";
    uf.PrintSets();
}

void Menu::DoCorrectness()
{
    std::cout << "\n--- 正确性验证 ---\n"
              << "1. 运行内置样例演示\n"
              << "2. 运行暴力对拍验证\n"
              << "0. 返回主菜单\n";

    int sub = -1;
    if (!ReadInt("请选择: ", sub))
        return;

    if (sub == 1)
    {
        RunBuiltinDemo();
    }
    else if (sub == 2)
    {
        bool ok = RunCrossCheck();
        std::cout << (ok ? "对拍验证结果：通过\n" : "对拍验证结果：失败\n");
    }
    else if (sub != 0)
    {
        std::cout << "无效选项\n";
    }
}

void Menu::DoBenchmark()
{
    RunScaleTest();
    RunMixTest();
    RunChainTest();
    RunCompareTest();
}

// ==================== 内置样例演示 ====================

void Menu::RunBuiltinDemo()
{
    const int demoN = 6;

    std::cout << "\n========== 内置样例演示（n = " << demoN << "） ==========\n";
    std::cout << "统一的合并序列：Unite(1,0), Unite(2,1), ..., Unite(5,4)\n";

    // 1. 朴素模式
    UnionFind plain(demoN, false, false);
    for (int i = 0; i + 1 < demoN; ++i)
        plain.UniteRoot(i + 1, i);
    std::cout << "\n【朴素模式】构造完成后的 parent 数组：\n";
    plain.PrintParent();
    std::cout << "FindRoot(0) = " << plain.FindRoot(0) << '\n';
    std::cout << "FindRoot(0) 之后（没有路径压缩，parent 不变）：\n";
    plain.PrintParent();
    plain.PrintSets();

    // 2. 仅路径压缩
    UnionFind pcOnly(demoN, true, false);
    for (int i = 0; i + 1 < demoN; ++i)
        pcOnly.UniteRoot(i + 1, i);
    std::cout << "\n【仅路径压缩】构造完成后的 parent 数组：\n";
    pcOnly.PrintParent();
    std::cout << "FindRoot(0) = " << pcOnly.FindRoot(0) << '\n';
    std::cout << "FindRoot(0) 之后的 parent 数组（路径被压平）：\n";
    pcOnly.PrintParent();
    pcOnly.PrintSets();

    // 3. 双优化
    UnionFind both(demoN, true, true);
    for (int i = 0; i + 1 < demoN; ++i)
        both.UniteRoot(i + 1, i);
    std::cout << "\n【双优化】构造完成后的 parent 数组（按秩合并保持树很矮）：\n";
    both.PrintParent();
    std::cout << "FindRoot(0) = " << both.FindRoot(0) << '\n';
    both.PrintSets();
}

// ==================== 主循环 ====================

Menu::Menu() : uf(10, true, true), n(10)
{
}

void Menu::Run()
{
    std::cout << "并查集（Union-Find）课程设计程序\n";
    std::cout << "默认已初始化：n = 10，双优化模式（路径压缩 + 按秩合并）\n";

    bool running = true;
    while (running)
    {
        ShowMenu();

        int choice = -1;
        if (!ReadInt("请输入选项(0-8): ", choice))
            continue;

        switch (choice)
        {
        case 1:
            InitUnionFind();
            break;
        case 2:
            DoUnite();
            break;
        case 3:
            DoConnected();
            break;
        case 4:
            DoFindRoot();
            break;
        case 5:
            DoSetSize();
            break;
        case 6:
            DoPrint();
            break;
        case 7:
            DoCorrectness();
            break;
        case 8:
            DoBenchmark();
            break;
        case 0:
            running = false;
            std::cout << "程序结束。\n";
            break;
        default:
            std::cout << "无效选项，请输入 0~8。\n";
            break;
        }
    }
}
