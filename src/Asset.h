// Asset.h - one city asset (air conditioner, water pump, electrical panel)
#ifndef ASSET_H
#define ASSET_H

#include <string>

struct Asset {
    int id;               // unique numeric ID (used by BST and hash table)
    std::string name;     // e.g. "Water Pump"
    char location;        // location letter A-G
    std::string status;   // e.g. "Operational", "Needs Repair", "Dispatched"
};

// Helpers for printing assets as a table
void printAssetHeader();
void printAssetRow(const Asset& a);

#endif
