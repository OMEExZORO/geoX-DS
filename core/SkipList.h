#ifndef SKIPLIST_H
#define SKIPLIST_H

#include <string>
#include <vector>
#include <random>

static const int SKIPLIST_MAX_LEVEL = 16;

struct SLNode {
    double      dist;
    std::string poiId;
    std::string poiName;
    std::vector<SLNode*> forward;

    SLNode(double d, const std::string& id, const std::string& name, int level)
        : dist(d), poiId(id), poiName(name), forward(level + 1, nullptr) {}
};

class SkipList {
    SLNode*     header;
    int         level_  = 0;
    int         size_   = 0;
    std::mt19937 rng;

    int randomLevel();

public:
    SkipList();
    ~SkipList();

    void insert(double dist, const std::string& poiId, const std::string& name);
    std::vector<std::pair<double, std::string>> topK(int k) const;
    int size()  const { return size_; }
    int level() const { return level_; }
};

#endif
