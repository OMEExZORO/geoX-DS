#ifndef SEGMENTTREE_H
#define SEGMENTTREE_H

#include <vector>
#include <string>
#include <climits>

struct RoadSegment {
    int    id;
    int    from, to;
    double length;
    int    traffic;
};

struct RangeResult {
    int    maxTraffic = INT_MIN;
    int    minTraffic = INT_MAX;
    double sumLength  = 0.0;
    int    count      = 0;
};

class SegmentTree {
    int               n;
    std::vector<RangeResult> tree;
    std::vector<RoadSegment> data;

    void buildRecursive(int node, int lo, int hi);
    RangeResult queryRecursive(int node, int lo, int hi, int l, int r) const;
    RangeResult merge(const RangeResult& a, const RangeResult& b) const;

public:
    void build(const std::vector<RoadSegment>& segments);
    RangeResult query(int l, int r) const;
    int  size() const { return n; }
};

#endif
