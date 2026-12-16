#pragma once

#include "unionfind.h"

// 终端交互菜单类：封装主菜单显示、用户输入以及各项功能的分发
class Menu
{
public:
    Menu();

    // 启动菜单主循环，直到用户选择退出
    void Run();

private:
    UnionFind uf;   // 当前操作的并查集实例
    int n;          // 当前并查集中的元素个数

    bool ReadInt(const char* prompt, int& value);
    void ShowMenu();

    // 主菜单各项功能
    void InitUnionFind();
    void DoUnite();
    void DoConnected();
    void DoFindRoot();
    void DoSetSize();
    void DoPrint();
    void DoCorrectness();
    void DoBenchmark();

    // 内置样例演示：展示路径压缩和按秩合并对树结构的影响
    void RunBuiltinDemo();
};
