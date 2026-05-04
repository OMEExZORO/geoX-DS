#ifndef AVLTREE_H
#define AVLTREE_H

#include <string>
#include "../utils/DataGenerator.h"

struct AVLNode {
    POI     poi;
    int     height = 1;
    AVLNode* left  = nullptr;
    AVLNode* right = nullptr;
};

class AVLTree {
    AVLNode* root = nullptr;
    int      nodeCount_ = 0;

    int      height(AVLNode* n) const;
    int      balance(AVLNode* n) const;
    AVLNode* rotateRight(AVLNode* y);
    AVLNode* rotateLeft(AVLNode* x);
    AVLNode* insert(AVLNode* node, const POI& poi);
    AVLNode* minNode(AVLNode* node) const;
    AVLNode* deleteNode(AVLNode* node, const std::string& id);
    POI*     search(AVLNode* node, const std::string& id) const;
    void     inorder(AVLNode* node, std::vector<POI>& out) const;
    void     deleteTree(AVLNode* node);

public:
    AVLTree()  = default;
    ~AVLTree() { deleteTree(root); }

    void            insert(const POI& poi);
    void            remove(const std::string& id);
    POI*            search(const std::string& id) const;
    std::vector<POI> inorder() const;
    int             getNodeCount() const { return nodeCount_; }
};

#endif
