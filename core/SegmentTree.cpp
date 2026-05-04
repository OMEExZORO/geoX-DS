#include "SegmentTree.h"
#include <algorithm>

RangeResult SegmentTree::merge(const RangeResult& a, const RangeResult& b) const {
    RangeResult r;
    r.maxTraffic = std::max(a.maxTraffic, b.maxTraffic);
    r.minTraffic = std::min(a.minTraffic, b.minTraffic);
    r.sumLength  = a.sumLength + b.sumLength;
    r.count      = a.count + b.count;
    return r;
}

void SegmentTree::buildRecursive(int node, int lo, int hi) {
    if (lo == hi) {
        tree[node].maxTraffic = data[lo].traffic;
        tree[node].minTraffic = data[lo].traffic;
        tree[node].sumLength  = data[lo].length;
        tree[node].count      = 1;
        return;
    }
    int mid = (lo + hi) / 2;
    buildRecursive(2*node,     lo,    mid);
    buildRecursive(2*node + 1, mid+1, hi);
    tree[node] = merge(tree[2*node], tree[2*node+1]);
}

RangeResult SegmentTree::queryRecursive(int node, int lo, int hi, int l, int r) const {
    if (r < lo || hi < l) {
        RangeResult empty;
        empty.maxTraffic = INT_MIN;
        empty.minTraffic = INT_MAX;
        return empty;
    }
    if (l <= lo && hi <= r) return tree[node];
    int mid = (lo + hi) / 2;
    return merge(queryRecursive(2*node,     lo,    mid, l, r),
                 queryRecursive(2*node + 1, mid+1, hi,  l, r));
}

void SegmentTree::build(const std::vector<RoadSegment>& segments) {
    data = segments;
    n    = (int)segments.size();
    tree.assign(4 * n, RangeResult{});
    if (n > 0) buildRecursive(1, 0, n - 1);
}

RangeResult SegmentTree::query(int l, int r) const {
    l = std::max(l, 0);
    r = std::min(r, n - 1);
    if (l > r) return {};
    return queryRecursive(1, 0, n - 1, l, r);
}
