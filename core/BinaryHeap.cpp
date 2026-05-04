#include "BinaryHeap.h"
#include <algorithm>
#include <stdexcept>

void BinaryHeap::siftUp(int i) {
    while (i > 0) {
        int p = (i - 1) / 2;
        if (heap[i].dist < heap[p].dist) { std::swap(heap[i], heap[p]); i = p; }
        else break;
    }
}

void BinaryHeap::siftDown(int i) {
    int n = (int)heap.size();
    while (true) {
        int smallest = i;
        int l = 2*i + 1, r = 2*i + 2;
        if (l < n && heap[l].dist < heap[smallest].dist) smallest = l;
        if (r < n && heap[r].dist < heap[smallest].dist) smallest = r;
        if (smallest != i) { std::swap(heap[i], heap[smallest]); i = smallest; }
        else break;
    }
}

void BinaryHeap::push(int vertex, double dist) {
    heap.push_back({vertex, dist});
    siftUp((int)heap.size() - 1);
}

BHNode BinaryHeap::popMin() {
    if (heap.empty()) throw std::runtime_error("BinaryHeap is empty");
    BHNode top = heap[0];
    heap[0] = heap.back();
    heap.pop_back();
    if (!heap.empty()) siftDown(0);
    ++extracts_;
    return top;
}
