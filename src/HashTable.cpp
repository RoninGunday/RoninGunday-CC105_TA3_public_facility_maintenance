// HashTable.cpp
#include "HashTable.h"
#include <iostream>

using namespace std;

HashTable::HashTable() {
    for (int i = 0; i < TABLE_SIZE; i++) buckets[i] = nullptr;
}

HashTable::~HashTable() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        HashNode* current = buckets[i];
        while (current != nullptr) {
            HashNode* nextNode = current->next;
            delete current;
            current = nextNode;
        }
    }
}

// Simple hash: remainder after dividing by the table size.
// Example: 103 % 10 = 3 and 113 % 10 = 3  -> a collision.
int HashTable::hashFunction(int id) const {
    return id % TABLE_SIZE;
}

bool HashTable::insert(Asset* asset) {
    int index = hashFunction(asset->id);

    // Reject duplicates first
    for (HashNode* cur = buckets[index]; cur != nullptr; cur = cur->next) {
        if (cur->asset->id == asset->id) return false;
    }

    // Add the new node at the front of the chain
    HashNode* node = new HashNode;
    node->asset = asset;
    node->next = buckets[index];
    buckets[index] = node;
    return true;
}

Asset* HashTable::search(int id, int& steps) const {
    steps = 0;
    int index = hashFunction(id);
    for (HashNode* cur = buckets[index]; cur != nullptr; cur = cur->next) {
        steps++;
        if (cur->asset->id == id) return cur->asset;
    }
    return nullptr;
}

void HashTable::print() const {
    cout << "Hash table (size " << TABLE_SIZE << ", index = ID % " << TABLE_SIZE << ")\n";
    bool foundCollision = false;
    for (int i = 0; i < TABLE_SIZE; i++) {
        cout << "  [" << i << "]";
        int count = 0;
        for (HashNode* cur = buckets[i]; cur != nullptr; cur = cur->next) {
            cout << " -> " << cur->asset->id;
            count++;
        }
        if (count == 0) cout << " (empty)";
        if (count >= 2) {
            cout << "   <-- COLLISION (" << count << " IDs share this bucket)";
            foundCollision = true;
        }
        cout << "\n";
    }
    if (!foundCollision) cout << "No collisions at the moment.\n";
}
