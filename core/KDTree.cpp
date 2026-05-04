#include "KDTree.h"
#include "../utils/Timer.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

static double dist2(double ax, double ay, double bx, double by) {
    return (ax - bx) * (ax - bx) + (ay - by) * (ay - by);
}

KDNode* KDTree::buildRecursive(std::vector<KDPoint>& pts, int lo, int hi, int depth) {
    if (lo >= hi) return nullptr;
    int axis = depth % 2;
    int mid  = (lo + hi) / 2;
    std::nth_element(pts.begin() + lo, pts.begin() + mid, pts.begin() + hi,
        [axis](const KDPoint& a, const KDPoint& b) {
            return axis == 0 ? a.x < b.x : a.y < b.y;
        });
    KDNode* node = new KDNode{ pts[mid] };
    ++nodeCount_;
    if (depth + 1 > depth_) depth_ = depth + 1;
    node->left  = buildRecursive(pts, lo,      mid,  depth + 1);
    node->right = buildRecursive(pts, mid + 1, hi,   depth + 1);
    return node;
}

void KDTree::searchRecursive(KDNode* node, double qx, double qy,
                              int depth, NNResult& best) const {
    if (!node) return;
    ++best.nodesVisited;
    double d2 = dist2(qx, qy, node->point.x, node->point.y);
    if (d2 < best.distance * best.distance) {
        best.distance = std::sqrt(d2);
        best.point    = node->point;
    }
    int    axis = depth % 2;
    double diff = (axis == 0) ? qx - node->point.x : qy - node->point.y;
    KDNode* near  = diff < 0 ? node->left  : node->right;
    KDNode* far_  = diff < 0 ? node->right : node->left;
    searchRecursive(near, qx, qy, depth + 1, best);
    if (std::abs(diff) < best.distance)
        searchRecursive(far_, qx, qy, depth + 1, best);
}

void KDTree::deleteTree(KDNode* node) {
    if (!node) return;
    deleteTree(node->left);
    deleteTree(node->right);
    delete node;
}

void KDTree::build(std::vector<KDPoint>& pts) {
    Timer t; t.start();
    root = buildRecursive(pts, 0, (int)pts.size(), 0);
    t.stop();
    buildMs_ = t.elapsedMilliseconds();
}

NNResult KDTree::nearestNeighbour(double qx, double qy) const {
    NNResult best;
    searchRecursive(root, qx, qy, 0, best);
    return best;
}
