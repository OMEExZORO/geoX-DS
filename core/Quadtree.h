#ifndef QUADTREE_H
#define QUADTREE_H

#include <string>
#include <vector>

struct QTPoint {
    double      x, y;
    std::string poiId;
    std::string poiName;
};

struct QTRect {
    double cx, cy, hw, hh;
    bool contains(double px, double py) const {
        return px >= cx - hw && px <= cx + hw &&
               py >= cy - hh && py <= cy + hh;
    }
    bool intersects(const QTRect& o) const {
        return std::abs(cx - o.cx) <= hw + o.hw &&
               std::abs(cy - o.cy) <= hh + o.hh;
    }
};

struct QTNode {
    QTRect             bounds;
    std::vector<QTPoint> points;
    QTNode* nw = nullptr;
    QTNode* ne = nullptr;
    QTNode* sw = nullptr;
    QTNode* se = nullptr;
    bool    divided = false;
    static const int CAPACITY = 4;
};

struct QTResult {
    QTPoint point;
    double  distance     = 1e18;
    int     cellsChecked = 0;
};

class Quadtree {
    QTNode* root = nullptr;
    int     nodeCount_ = 0;

    void subdivide(QTNode* node);
    bool insertNode(QTNode* node, const QTPoint& p);
    void nearestSearch(QTNode* node, double qx, double qy, QTResult& best) const;
    void deleteTree(QTNode* node);

public:
    Quadtree(double cx, double cy, double hw, double hh);
    ~Quadtree();

    void     insert(const QTPoint& p);
    QTResult nearest(double qx, double qy) const;
    int      getNodeCount() const { return nodeCount_; }
};

#endif
