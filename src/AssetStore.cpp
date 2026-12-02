// AssetStore.cpp
#include "AssetStore.h"
#include <iostream>

using namespace std;

AssetStore::AssetStore() {}

AssetStore::~AssetStore() {
    for (size_t i = 0; i < assets.size(); i++) delete assets[i];
}

bool AssetStore::addAsset(int id, const string& name, char location,
                          const string& status, string& error) {
    // Step 1: reject duplicate BEFORE changing anything
    int steps;
    if (hashTable.search(id, steps) != nullptr) {
        error = "Asset ID " + to_string(id) + " already exists. Rejected.";
        return false;
    }

    // Step 2: store ONE record
    Asset* a = new Asset;
    a->id = id;
    a->name = name;
    a->location = location;
    a->status = status;
    assets.push_back(a);

    // Step 3: add the same pointer to both indexes
    bst.insert(a);
    hashTable.insert(a);
    return true;
}

Asset* AssetStore::findBST(int id, int& steps) const {
    return bst.search(id, steps);
}

Asset* AssetStore::findHash(int id, int& steps) const {
    return hashTable.search(id, steps);
}

Asset* AssetStore::findHash(int id) const {
    int steps;
    return hashTable.search(id, steps);
}

void AssetStore::printInOrder() const { bst.printInOrder(); }

void AssetStore::printHashTable() const { hashTable.print(); }

int AssetStore::count() const { return (int)assets.size(); }

// Returns true if a should come before b: name first, then ID.
static bool comesBefore(const Asset* a, const Asset* b) {
    if (a->name != b->name) return a->name < b->name;
    return a->id < b->id;
}

void AssetStore::printSortedReport() const {
    if (assets.empty()) {
        cout << "No assets to report.\n";
        return;
    }

    vector<Asset*> sorted = assets;   // copy of pointers; original stays unchanged

    // Insertion sort (a comparison sort)
    for (size_t i = 1; i < sorted.size(); i++) {
        Asset* key = sorted[i];
        int j = (int)i - 1;
        while (j >= 0 && comesBefore(key, sorted[j])) {
            sorted[j + 1] = sorted[j];
            j--;
        }
        sorted[j + 1] = key;
    }

    cout << "Asset report sorted by name (ties broken by ID)\n";
    printAssetHeader();
    for (size_t i = 0; i < sorted.size(); i++) printAssetRow(*sorted[i]);
}
