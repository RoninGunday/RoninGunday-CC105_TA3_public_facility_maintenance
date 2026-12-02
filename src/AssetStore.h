// AssetStore.h - the ONE authoritative collection of assets.
// OWNERSHIP: AssetStore creates every Asset with 'new' and deletes them all
// in its destructor. The BST and hash table only keep pointers to them.
#ifndef ASSETSTORE_H
#define ASSETSTORE_H

#include <string>
#include <vector>
#include "Asset.h"
#include "BST.h"
#include "HashTable.h"

class AssetStore {
public:
    AssetStore();
    ~AssetStore();

    bool addAsset(int id, const std::string& name, char location,
                  const std::string& status, std::string& error);

    Asset* findBST(int id, int& steps) const;
    Asset* findHash(int id, int& steps) const;
    Asset* findHash(int id) const;

    void printInOrder() const;       // BST in-order (ascending ID)
    void printHashTable() const;
    void printSortedReport() const;  // sorted by name, then ID
    int count() const;

private:
    std::vector<Asset*> assets;
    BST bst;
    HashTable hashTable;

    AssetStore(const AssetStore&) = delete;
    AssetStore& operator=(const AssetStore&) = delete;
};

#endif
