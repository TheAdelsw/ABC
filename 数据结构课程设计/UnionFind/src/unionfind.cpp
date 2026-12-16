#include "unionfind.h"
#include <map>


UnionFind::UnionFind(int n, bool pc, bool byRank)
{
    this->usePathCompression = pc;
    this->useUnionByRank = byRank;

    this->nodes.resize(n);
    for(int i = 0; i < n; i++)
    {
        UFNode node{i, 1, 1};
        this->nodes[i] = node;
    }

    this->set_cnt = n;

}





int UnionFind::FindRoot(int x)
{
    if(!this->Valid(x)) { std::cout<<"[Error] 数值越界\n"; return -1; }
    //找到了根
    if(this->nodes[x].parent == x) return x;
    if(this->usePathCompression)    //使用路径压缩
    {
        return this->nodes[x].parent = this->FindRoot(this->nodes[x].parent);
    }
    return this->FindRoot(this->nodes[x].parent);   //递归查找
}




bool UnionFind::UniteRoot(int a, int b)
{
    if(!this->Valid(a) || !this->Valid(b))
    {
        std::cout<<"[Error] 数值越界\n";
        return false;
    }
    int ra = FindRoot(a);
    int rb = FindRoot(b);
    if (ra == rb) return false;     //如果本身已经在一个集合
    if (useUnionByRank)
    {
        if (nodes[ra].rank < nodes[rb].rank)
            std::swap(ra, rb);          //保证 ra 是秩大的根
        nodes[rb].parent = ra;          //低秩rb挂高秩ra
        nodes[ra].setsize += nodes[rb].setsize;
        if (nodes[ra].rank == nodes[rb].rank)
            nodes[ra].rank++;           //高度相等时新根秩++
    }
    else
    {
        nodes[rb].parent = ra;          //普通合并
        nodes[ra].setsize += nodes[rb].setsize;
    }
    this->set_cnt--;
    return true;
}




bool UnionFind::Valid(int x)
{
    if(x < 0)return false;
    if(x >= this->nodes.size()) return false;

    return true;
}













bool UnionFind::Connected(int a, int b)
{
    int ra = FindRoot(a);
    int rb = FindRoot(b);

    return ra == rb;

}


int UnionFind::Count() const
{
    return this->set_cnt;
}


int UnionFind::SetSize(int x)
{
    if(!this->Valid(x))
    {
        std::cout<<"[Error] 数值越界\n";
        return -1;
    }


    int r = this->FindRoot(x);

    return nodes[r].setsize;

}


void UnionFind::PrintParent() const
{
    std::cout<<"[ \n";
    int cnt = 0;
    for(auto& x : this->nodes)
    {
        std::cout<<"id: "<<cnt++<<" parent: "<<x.parent<<"\n";
    }

    std::cout<<" ]\n";

}


void UnionFind::PrintSets()
{
    // 按根节点分组 map的键是代表元 值是该集合的所有成员
    std::map<int, std::vector<int>> groups;

    for(int i = 0; i < static_cast<int>(this->nodes.size()); ++i)
    {
        groups[this->FindRoot(i)].push_back(i);
    }

    std::cout << "当前共有 " << groups.size() << " 个集合：\n";
    for(std::map<int, std::vector<int>>::iterator it = groups.begin(); it != groups.end(); ++it)
    {
        std::cout << "{ ";
        for(int x : it->second)
            std::cout << x << " ";
        std::cout << "}  代表元: " << it->first << "\n";
    }
}



