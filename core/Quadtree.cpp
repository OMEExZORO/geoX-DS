#include "Quadtree.h"
#include <cmath>
#include <algorithm>

Quadtree::Quadtree(double cx, double cy, double hw, double hh) {
    root = new QTNode{ {cx, cy, hw, hh} };
    ++nodeCount_;
}

Quadtree::~Quadtree() {
    deleteTree(root);
}

void Quadtree::deleteTree(QTNode* node) {
    if (!node) return;
    deleteTree(node->nw); deleteTree(node->ne);
    deleteTree(node->sw); deleteTree(node->se);
    delete node;
}

void Quadtree::subdivide(QTNode* node) {
    double hw = node->bounds.hw / 2;
    double hh = node->bounds.hh / 2;
    double cx = node->bounds.cx;
    double cy = node->bounds.cy;
    node->nw = new QTNode{ {cx - hw, cy + hh, hw, hh} }; ++nodeCount_;
    node->ne = new QTNode{ {cx + hw, cy + hh, hw, hh} }; ++nodeCount_;
    node->sw = new QTNode{ {cx - hw, cy - hh, hw, hh} }; ++nodeCount_;
    node->se = new QTNode{ {cx + hw, cy - hh, hw, hh} }; ++nodeCount_;
    node->divided = true;
    for (const auto& p : node->points) {
        insertNode(node->nw, p) || insertNode(node->ne, p) ||
        insertNode(node->sw, p) || insertNode(node->se, p);
    }
    node->points.clear();
}

bool Quadtree::insertNode(QTNode* node, const QTPoint& p) {
    if (!node->bounds.contains(p.x, p.y)) return false;
    if (!node->divided && (int)node->points.size() < QTNode::CAPACITY) {
        node->points.push_back(p);
        return true;
    }
    if (!node->divided) subdivide(node);
    return insertNode(node->nw, p) || insertNode(node->ne, p) ||
           insertNode(node->sw, p) || insertNode(node->se, p);
}

void Quadtree::insert(const QTPoint& p) {
    insertNode(root, p);
}

void Quadtree::nearestSearch(QTNode* node, double qx, double qy, QTResult& best) const {
    if (!node) return;
    double dx = std::max(0.0, std::abs(qx - node->bounds.cx) - node->bounds.hw);
    double dy = std::max(0.0, std::abs(qy - node->bounds.cy) - node->bounds.hh);
    if (std::sqrt(dx*dx + dy*dy) >= best.distance) return;
    ++best.cellsChecked;
    for (const auto& p : node->points) {
        double d = std::sqrt((p.x-qx)*(p.x-qx) + (p.y-qy)*(p.y-qy));
        if (d < best.distance) {
            best.distance = d;
            best.point    = p;
        }
    }
    if (node->divided) {
        nearestSearch(node->nw, qx, qy, best);
        nearestSearch(node->ne, qx, qy, best);
        nearestSearch(node->sw, qx, qy, best);
        nearestSearch(node->se, qx, qy, best);
    }
}

QTResult Quadtree::nearest(double qx, double qy) const {
    QTResult res;
    nearestSearch(root, qx, qy, res);
    return res;
}
