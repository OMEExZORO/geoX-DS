#include "SkipList.h"
#include <climits>

SkipList::SkipList() : rng(std::random_device{}()) {
    header = new SLNode(-1e18, "", "", SKIPLIST_MAX_LEVEL);
}

SkipList::~SkipList() {
    SLNode* cur = header;
    while (cur) {
        SLNode* next = cur->forward[0];
        delete cur;
        cur = next;
    }
}

int SkipList::randomLevel() {
    std::uniform_real_distribution<double> dist(0.0, 1.0);
    int lvl = 0;
    while (dist(rng) < 0.5 && lvl < SKIPLIST_MAX_LEVEL) ++lvl;
    return lvl;
}

void SkipList::insert(double dist_, const std::string& poiId, const std::string& name) {
    std::vector<SLNode*> update(SKIPLIST_MAX_LEVEL + 1, nullptr);
    SLNode* cur = header;
    for (int i = level_; i >= 0; --i) {
        while (cur->forward[i] && cur->forward[i]->dist < dist_)
            cur = cur->forward[i];
        update[i] = cur;
    }
    int newLevel = randomLevel();
    if (newLevel > level_) {
        for (int i = level_ + 1; i <= newLevel; ++i) update[i] = header;
        level_ = newLevel;
    }
    SLNode* newNode = new SLNode(dist_, poiId, name, newLevel);
    for (int i = 0; i <= newLevel; ++i) {
        newNode->forward[i]  = update[i]->forward[i];
        update[i]->forward[i] = newNode;
    }
    ++size_;
}

std::vector<std::pair<double, std::string>> SkipList::topK(int k) const {
    std::vector<std::pair<double, std::string>> result;
    SLNode* cur = header->forward[0];
    while (cur && (int)result.size() < k) {
        result.push_back({cur->dist, cur->poiName + " [" + cur->poiId + "]"});
        cur = cur->forward[0];
    }
    return result;
}
