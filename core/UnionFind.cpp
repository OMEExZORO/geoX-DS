#include "UnionFind.h"

UnionFind::UnionFind(int n) : parent(n), rank_(n, 0), components_(n) {
    for (int i = 0; i < n; ++i) parent[i] = i;
}

int UnionFind::find(int x) {
    if (parent[x] != x) parent[x] = find(parent[x]);
    return parent[x];
}

bool UnionFind::unite(int x, int y) {
    int px = find(x), py = find(y);
    if (px == py) return false;
    if (rank_[px] < rank_[py]) std::swap(px, py);
    parent[py] = px;
    if (rank_[px] == rank_[py]) ++rank_[px];
    --components_;
    return true;
}

bool UnionFind::connected(int x, int y) {
    return find(x) == find(y);
}
