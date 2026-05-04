#ifndef BINARYHEAP_H
#define BINARYHEAP_H

#include <vector>

struct BHNode {
    int    vertex;
    double dist;
};

class BinaryHeap {
    std::vector<BHNode> heap;
    int extracts_ = 0;

    void siftUp(int i);
    void siftDown(int i);

public:
    void push(int vertex, double dist);
    BHNode popMin();
    bool   empty() const { return heap.empty(); }
    int    size()  const { return (int)heap.size(); }
    int    getExtracts() const { return extracts_; }
};

#endif
