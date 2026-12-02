// BST.h - Binary Search Tree that indexes assets by ID
// The tree owns its NODES, but NOT the Asset objects (AssetStore owns those).
#ifndef BST_H
#define BST_H

#include "Asset.h"

struct BSTNode {
    Asset* asset;      // pointer to the shared asset record
    BSTNode* left;
    BSTNode* right;
};

class BST {
public:
    BST();
    ~BST();

    bool insert(Asset* asset);                 // false if ID already exists
    Asset* search(int id, int& steps) const;   // steps = nodes visited
    void printInOrder() const;                 // ascending by ID

private:
    BSTNode* root;

    BSTNode* insertNode(BSTNode* node, Asset* asset, bool& inserted);
    void inOrder(const BSTNode* node) const;
    void destroy(BSTNode* node);

    BST(const BST&) = delete;
    BST& operator=(const BST&) = delete;
};

#endif
