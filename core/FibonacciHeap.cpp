#include "FibonacciHeap.h"
#include <cmath>
#include <vector>
#include <stdexcept>

FibonacciHeap::~FibonacciHeap() {
    if (!minNode_) return;
    std::vector<FibNode*> stack;
    FibNode* cur = minNode_;
    do {
        stack.push_back(cur);
        cur = cur->right;
    } while (cur != minNode_);
    while (!stack.empty()) {
        FibNode* n = stack.back(); stack.pop_back();
        if (n->child) {
            FibNode* c = n->child;
            do { stack.push_back(c); c = c->right; } while (c != n->child);
        }
        delete n;
    }
}

void FibonacciHeap::addToRootList(FibNode* node) {
    node->parent = nullptr;
    if (!minNode_) {
        node->left = node->right = node;
        minNode_ = node;
    } else {
        node->right = minNode_;
        node->left  = minNode_->left;
        minNode_->left->right = node;
        minNode_->left = node;
        if (node->key < minNode_->key) minNode_ = node;
    }
}

void FibonacciHeap::removeFromRootList(FibNode* node) {
    node->left->right = node->right;
    node->right->left = node->left;
}

FibNode* FibonacciHeap::insert(int vertex, double key) {
    FibNode* node = new FibNode;
    node->vertex = vertex;
    node->key    = key;
    node->left = node->right = node;
    addToRootList(node);
    ++size_;
    ++inserts_;
    return node;
}

void FibonacciHeap::link(FibNode* y, FibNode* x) {
    removeFromRootList(y);
    y->parent = x;
    if (!x->child) {
        x->child = y;
        y->left = y->right = y;
    } else {
        y->right = x->child;
        y->left  = x->child->left;
        x->child->left->right = y;
        x->child->left = y;
    }
    ++x->degree;
    y->marked = false;
}

void FibonacciHeap::consolidate() {
    int maxDeg = (int)(std::log2(size_) + 2);
    std::vector<FibNode*> A(maxDeg + 1, nullptr);

    std::vector<FibNode*> roots;
    FibNode* cur = minNode_;
    do { roots.push_back(cur); cur = cur->right; } while (cur != minNode_);

    for (FibNode* w : roots) {
        FibNode* x = w;
        int d = x->degree;
        while (d <= maxDeg && A[d]) {
            FibNode* y = A[d];
            if (x->key > y->key) std::swap(x, y);
            link(y, x);
            A[d] = nullptr;
            ++d;
        }
        if (d <= maxDeg) A[d] = x;
    }

    minNode_ = nullptr;
    for (FibNode* node : A) {
        if (!node) continue;
        node->left = node->right = node;
        if (!minNode_) {
            minNode_ = node;
        } else {
            node->right = minNode_;
            node->left  = minNode_->left;
            minNode_->left->right = node;
            minNode_->left = node;
            if (node->key < minNode_->key) minNode_ = node;
        }
    }
}

HeapResult FibonacciHeap::extractMin() {
    if (!minNode_) throw std::runtime_error("Fibonacci Heap is empty");
    FibNode* z = minNode_;
    if (z->child) {
        std::vector<FibNode*> children;
        FibNode* c = z->child;
        do { children.push_back(c); c = c->right; } while (c != z->child);
        for (FibNode* ch : children) addToRootList(ch);
    }
    removeFromRootList(z);
    if (z == z->right) {
        minNode_ = nullptr;
    } else {
        minNode_ = z->right;
        consolidate();
    }
    --size_;
    ++extracts_;
    HeapResult res{ z->vertex, z->key };
    delete z;
    return res;
}

void FibonacciHeap::cut(FibNode* x, FibNode* y) {
    if (x->right == x) y->child = nullptr;
    else {
        x->left->right = x->right;
        x->right->left = x->left;
        if (y->child == x) y->child = x->right;
    }
    --y->degree;
    addToRootList(x);
    x->marked = false;
}

void FibonacciHeap::cascadingCut(FibNode* y) {
    FibNode* z = y->parent;
    if (z) {
        if (!y->marked) y->marked = true;
        else { cut(y, z); cascadingCut(z); }
    }
}

void FibonacciHeap::decreaseKey(FibNode* node, double newKey) {
    node->key = newKey;
    FibNode* p = node->parent;
    if (p && node->key < p->key) { cut(node, p); cascadingCut(p); }
    if (node->key < minNode_->key) minNode_ = node;
    ++decreases_;
}
