#ifndef KDTREE_H
#define KDTREE_H

#include <string>
#include <vector>


struct KDPoint {
    double      x, y;
    std::string poiId;
    std::string poiName;
    int         index;
};


struct NNResult {
    KDPoint point;
    double  distance   = 1e18;
    int     nodesVisited = 0;
};


struct KDNode {
    KDPoint point;
    KDNode* left  = nullptr;
    KDNode* right = nullptr;
};


class KDTree {
    KDNode* root = nullptr;
    int     nodeCount_ = 0;
    int     depth_     = 0;
    double  buildMs_   = 0.0;

    KDNode* buildRecursive(std::vector<KDPoint>& pts, int lo, int hi, int depth);
    void    searchRecursive(KDNode* node, double qx, double qy, int depth,
                            NNResult& best) const;
    void    deleteTree(KDNode* node);

public:
    KDTree()  = default;
    ~KDTree() { deleteTree(root); }

    void     build(std::vector<KDPoint>& pts);
    NNResult nearestNeighbour(double qx, double qy) const;

    int    getNodeCount()  const { return nodeCount_; }
    int    getDepth()      const { return depth_; }
    double getBuildTimeMs() const { return buildMs_; }
};

#endif
