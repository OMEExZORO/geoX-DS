#include "AVLTree.h"
#include <algorithm>

int AVLTree::height(AVLNode* n) const {
    return n ? n->height : 0;
}

int AVLTree::balance(AVLNode* n) const {
    return n ? height(n->left) - height(n->right) : 0;
}

AVLNode* AVLTree::rotateRight(AVLNode* y) {
    AVLNode* x  = y->left;
    AVLNode* T2 = x->right;
    x->right = y;
    y->left  = T2;
    y->height = 1 + std::max(height(y->left), height(y->right));
    x->height = 1 + std::max(height(x->left), height(x->right));
    return x;
}

AVLNode* AVLTree::rotateLeft(AVLNode* x) {
    AVLNode* y  = x->right;
    AVLNode* T2 = y->left;
    y->left  = x;
    x->right = T2;
    x->height = 1 + std::max(height(x->left), height(x->right));
    y->height = 1 + std::max(height(y->left), height(y->right));
    return y;
}

AVLNode* AVLTree::insert(AVLNode* node, const POI& poi) {
    if (!node) {
        ++nodeCount_;
        return new AVLNode{poi};
    }
    if (poi.id < node->poi.id)       node->left  = insert(node->left,  poi);
    else if (poi.id > node->poi.id)  node->right = insert(node->right, poi);
    else                             return node;

    node->height = 1 + std::max(height(node->left), height(node->right));
    int bf = balance(node);

    if (bf > 1 && poi.id < node->left->poi.id)   return rotateRight(node);
    if (bf < -1 && poi.id > node->right->poi.id)  return rotateLeft(node);
    if (bf > 1 && poi.id > node->left->poi.id) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }
    if (bf < -1 && poi.id < node->right->poi.id) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }
    return node;
}

AVLNode* AVLTree::minNode(AVLNode* node) const {
    AVLNode* cur = node;
    while (cur->left) cur = cur->left;
    return cur;
}

AVLNode* AVLTree::deleteNode(AVLNode* node, const std::string& id) {
    if (!node) return nullptr;
    if (id < node->poi.id)       node->left  = deleteNode(node->left,  id);
    else if (id > node->poi.id)  node->right = deleteNode(node->right, id);
    else {
        if (!node->left || !node->right) {
            AVLNode* tmp = node->left ? node->left : node->right;
            delete node;
            --nodeCount_;
            return tmp;
        }
        AVLNode* tmp = minNode(node->right);
        node->poi    = tmp->poi;
        node->right  = deleteNode(node->right, tmp->poi.id);
    }
    node->height = 1 + std::max(height(node->left), height(node->right));
    int bf = balance(node);
    if (bf > 1 && balance(node->left) >= 0)   return rotateRight(node);
    if (bf > 1 && balance(node->left) < 0) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }
    if (bf < -1 && balance(node->right) <= 0)  return rotateLeft(node);
    if (bf < -1 && balance(node->right) > 0) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }
    return node;
}

POI* AVLTree::search(AVLNode* node, const std::string& id) const {
    if (!node) return nullptr;
    if (id == node->poi.id) return &node->poi;
    if (id < node->poi.id)  return search(node->left,  id);
    return search(node->right, id);
}

void AVLTree::inorder(AVLNode* node, std::vector<POI>& out) const {
    if (!node) return;
    inorder(node->left, out);
    out.push_back(node->poi);
    inorder(node->right, out);
}

void AVLTree::deleteTree(AVLNode* node) {
    if (!node) return;
    deleteTree(node->left);
    deleteTree(node->right);
    delete node;
}

void AVLTree::insert(const POI& poi)             { root = insert(root, poi); }
void AVLTree::remove(const std::string& id)      { root = deleteNode(root, id); }
POI* AVLTree::search(const std::string& id) const { return search(root, id); }

std::vector<POI> AVLTree::inorder() const {
    std::vector<POI> out;
    inorder(root, out);
    return out;
}
