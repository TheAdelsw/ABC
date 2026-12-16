#pragma once


#include <vector>
#include <iostream>

struct UFNode
{
    int parent;     //根节点 默认等于自己
    int rank;       //当前所属树的高度
    int setsize;    //当前集合的元素个数

};






//并查集的类


class UnionFind
{
public:

    explicit UnionFind(int n, bool pc = false, bool byRank = false);
    int FindRoot(int x);            //查找根
    bool UniteRoot(int a, int b);   //合并根

private:

    bool usePathCompression = false;    //路径压缩
    bool useUnionByRank = false;        //按秩合并

    std::vector<UFNode> nodes;          //节点
    int set_cnt = 0;                    //集合计数

    bool Valid(int x);                  //判断输入数值是否合法

public:
//功能函数
    bool Connected(int a, int b);   //查看两个点是否属于同一集合
    int SetSize(int x);    //当前元素所属集合的元素个数
    int Count() const;     //当前集合的个数
    void PrintParent() const;    //打印所有元素的根
    void PrintSets();            //按集合分组打印所有集合及成员



};