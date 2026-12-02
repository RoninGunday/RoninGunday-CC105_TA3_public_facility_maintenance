// BST.cpp
#include "BST.h"
#include <iostream>

using namespace std;

BST::BST() : root(nullptr) {}

BST::~BST() { destroy(root); }

// Frees every node (post-order: children first, then the node itself)
void BST::destroy(BSTNode* node) {
    if (node == nullptr) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

BSTNode* BST::insertNode(BSTNode* node, Asset* asset, bool& inserted) {
    if (node == nullptr) {
        BSTNode* n = new BSTNode;
        n->asset = asset;
        n->left = nullptr;
        n->right = nullptr;
        inserted = true;
        return n;
    }
    if (asset->id < node->asset->id) {
        node->left = insertNode(node->left, asset, inserted);
    } else if (asset->id > node->asset->id) {
        node->right = insertNode(node->right, asset, inserted);
    }
    // equal ID: do nothing, inserted stays false
    return node;
}

bool BST::insert(Asset* asset) {
    bool inserted = false;
    root = insertNode(root, asset, inserted);
    return inserted;
}

Asset* BST::search(int id, int& steps) const {
    steps = 0;
    BSTNode* current = root;
    while (current != nullptr) {
        steps++;
        if (id == current->asset->id) return current->asset;
        if (id < current->asset->id) current = current->left;
        else current = current->right;
    }
    return nullptr;
}

void BST::inOrder(const BSTNode* node) const {
    if (node == nullptr) return;
    inOrder(node->left);       // smaller IDs first
    printAssetRow(*node->asset);
    inOrder(node->right);      // then larger IDs
}

void BST::printInOrder() const {
    if (root == nullptr) {
        cout << "The BST is empty.\n";
        return;
    }
    printAssetHeader();
    inOrder(root);
}
