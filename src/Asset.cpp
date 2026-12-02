// Asset.cpp
#include "Asset.h"
#include <iostream>
#include <iomanip>

using namespace std;

void printAssetHeader() {
    cout << left << setw(8) << "ID" << setw(20) << "Name"
         << setw(10) << "Location" << "Status" << "\n";
    cout << string(55, '-') << "\n";
}

void printAssetRow(const Asset& a) {
    cout << left << setw(8) << a.id << setw(20) << a.name
         << setw(10) << a.location << a.status << "\n";
}
