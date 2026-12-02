// HashTable.h - Hash table (separate chaining) that indexes assets by ID
// The table owns its chain NODES, but NOT the Asset objects.
#ifndef HASHTABLE_H
#define HASHTABLE_H

#include "Asset.h"

const int TABLE_SIZE = 10;

struct HashNode {
    Asset* asset;
    HashNode* next;
};

class HashTable {
public:
    HashTable();
    ~HashTable();

    bool insert(Asset* asset);                 // false if ID already exists
    Asset* search(int id, int& steps) const;   // steps = nodes checked
    void print() const;                        // shows every bucket + collisions

private:
    HashNode* buckets[TABLE_SIZE];

    int hashFunction(int id) const;

    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;
};

#endif
