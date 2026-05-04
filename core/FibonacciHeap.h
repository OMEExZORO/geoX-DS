#ifndef FIBONACCIHEAP_H
#define FIBONACCIHEAP_H

#include <string>
#include <vector>
#include <unordered_map>
#include <climits>

struct FibNode {
    int         vertex;
    double      key;
    int         degree  = 0;
    bool        marked  = false;
    FibNode*    parent  = nullptr;
    FibNode*    child   = nullptr;
    FibNode*    left    = nullptr;
    FibNode*    right   = nullptr;
};

struct HeapResult {
    int    vertex;
    double dist;
};

class FibonacciHeap {
    FibNode* minNode_  = nullptr;
    int      size_     = 0;
    int      inserts_  = 0;
    int      extracts_ = 0;
    int      decreases_= 0;

    void     link(FibNode* y, FibNode* x);
    void     consolidate();
    void     cut(FibNode* x, FibNode* y);
    void     cascadingCut(FibNode* y);
    void     addToRootList(FibNode* node);
    void     removeFromRootList(FibNode* node);

public:
    FibonacciHeap()  = default;
    ~FibonacciHeap();

    FibNode* insert(int vertex, double key);
    HeapResult extractMin();
    void       decreaseKey(FibNode* node, double newKey);
    bool       empty() const { return minNode_ == nullptr; }
    int        size()  const { return size_; }
    int        getInserts()   const { return inserts_; }
    int        getExtracts()  const { return extracts_; }
    int        getDecreases() const { return decreases_; }
};

#endif
