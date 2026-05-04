#ifndef UNIONFIND_H
#define UNIONFIND_H

#include <vector>
#include <unordered_map>
#include <string>

class UnionFind {
    std::vector<int> parent;
    std::vector<int> rank_;
    int              components_;

public:
    explicit UnionFind(int n);

    int  find(int x);
    bool unite(int x, int y);
    bool connected(int x, int y);
    int  components() const { return components_; }
    int  size()       const { return (int)parent.size(); }
};

#endif
