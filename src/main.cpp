// main.cpp - Smart City Infrastructure and Resource Management System
// CC105 Terminal Assessment 3 - Group 3: Public Facility Maintenance
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <vector>
#include <string>
#include <cctype>

#include "Asset.h"
#include "Request.h"
#include "AssetStore.h"
#include "Heap.h"
#include "Graph.h"
#include "Utils.h"

using namespace std;

// ============================================================
//  Loading the demo data from text files
// ============================================================

bool shouldSkip(const string& line) {
    string t = trim(line);
    return t.empty() || t[0] == '#';
}

int loadLocations(const string& path, Graph& graph) {
    ifstream file(path.c_str());
    if (!file) { cout << "Could not open " << path << "\n"; return 0; }
    string line;
    int count = 0;
    while (getline(file, line)) {
        if (shouldSkip(line)) continue;
        stringstream ss(line);
        string letter, name;
        getline(ss, letter, '|');
        getline(ss, name);
        letter = trim(letter);
        name = trim(name);
        string error;
        if (letter.size() != 1 || name.empty() ||
            !graph.addLocation((char)toupper((unsigned char)letter[0]), name, error)) {
            cout << "  Skipped location line: " << line << " " << error << "\n";
        } else {
            count++;
        }
    }
    return count;
}

int loadLinks(const string& path, Graph& graph) {
    ifstream file(path.c_str());
    if (!file) { cout << "Could not open " << path << "\n"; return 0; }
    string line;
    int count = 0;
    while (getline(file, line)) {
        if (shouldSkip(line)) continue;
        stringstream ss(line);
        string a, b;
        getline(ss, a, '|');
        getline(ss, b);
        a = trim(a);
        b = trim(b);
        string error;
        if (a.size() != 1 || b.size() != 1 ||
            !graph.addLink((char)toupper((unsigned char)a[0]),
                           (char)toupper((unsigned char)b[0]), error)) {
            cout << "  Skipped link line: " << line << " " << error << "\n";
        } else {
            count++;
        }
    }
    return count;
}

int loadAssets(const string& path, AssetStore& store, const Graph& graph) {
    ifstream file(path.c_str());
    if (!file) { cout << "Could not open " << path << "\n"; return 0; }
    string line;
    int count = 0;
    while (getline(file, line)) {
        if (shouldSkip(line)) continue;
        stringstream ss(line);
        string idText, name, loc, status;
        getline(ss, idText, '|');
        getline(ss, name, '|');
        getline(ss, loc, '|');
        getline(ss, status, '|');
        name = trim(name);
        loc = trim(loc);
        status = trim(status);
        if (status.empty()) status = "Operational";

        int id;
        if (!toInt(idText, id) || id <= 0 || name.empty() ||
            loc.size() != 1 || !graph.isValidLocation(loc[0])) {
            cout << "  Skipped asset line: " << line << "\n";
            continue;
        }
        string error;
        if (store.addAsset(id, name, (char)toupper((unsigned char)loc[0]), status, error)) {
            count++;
        } else {
            cout << "  " << error << "\n";
        }
    }
    return count;
}

// Adds a request only if the asset exists and the urgency is 1-5.
bool submitRequest(const AssetStore& store, RequestHeap& heap,
                   int assetId, int urgency, string& message) {
    if (urgency < 1 || urgency > 5) {
        message = "Urgency must be from 1 to 5.";
        return false;
    }
    if (store.findHash(assetId) == nullptr) {
        message = "Asset " + to_string(assetId) + " does not exist. Request rejected.";
        return false;
    }
    Request r = heap.makeRequest(assetId, urgency);
    heap.push(r);
    message = "Request R" + to_string(r.requestId) + " accepted (asset " +
              to_string(assetId) + ", urgency " + to_string(urgency) +
              ", arrival " + to_string(r.arrival) + ").";
    return true;
}

int loadRequests(const string& path, const AssetStore& store, RequestHeap& heap) {
    ifstream file(path.c_str());
    if (!file) { cout << "Could not open " << path << "\n"; return 0; }
    string line;
    int count = 0;
    while (getline(file, line)) {
        if (shouldSkip(line)) continue;
        stringstream ss(line);
        string assetText, urgencyText;
        getline(ss, assetText, '|');
        getline(ss, urgencyText, '|');
        int assetId, urgency;
        string message;
        if (!toInt(assetText, assetId) || !toInt(urgencyText, urgency) ||
            !submitRequest(store, heap, assetId, urgency, message)) {
            cout << "  Skipped request line: " << line << " " << message << "\n";
        } else {
            count++;
        }
    }
    return count;
}

// ============================================================
//  Helpers for the menu
// ============================================================

void printRoute(const Graph& graph, const vector<char>& path) {
    cout << "  Path: ";
    for (size_t i = 0; i < path.size(); i++) {
        cout << path[i] << " (" << graph.locationName(path[i]) << ")";
        if (i + 1 < path.size()) cout << " -> ";
    }
    cout << "\n  Number of road links: " << path.size() - 1 << "\n";
}

// Asks for a depot letter. Empty input = A. Returns false if invalid.
bool readDepot(const Graph& graph, char& depot) {
    string line;
    if (!readLine("Depot location letter [A]: ", line)) line = "";
    if (line.empty()) line = "A";
    if (line.size() != 1 || !graph.isValidLocation(line[0])) {
        cout << "  Invalid location '" << line << "'. Use a letter that exists on the map.\n";
        return false;
    }
    depot = (char)toupper((unsigned char)line[0]);
    return true;
}

void showLocations(const Graph& graph) {
    cout << "Locations: ";
    for (char c = 'A'; c <= 'Z'; c++) {
        if (graph.isValidLocation(c)) cout << c << "=" << graph.locationName(c) << "  ";
    }
    cout << "\n";
}

// ============================================================
//  Menu actions
// ============================================================

// 1. Asset entry
void assetEntry(AssetStore& store, const Graph& graph) {
    int id;
    if (!readInt("Asset ID (1-999999): ", 1, 999999, id)) return;

    string name;
    if (!readLine("Asset name: ", name)) return;
    if (name.empty()) { cout << "  Name cannot be empty.\n"; return; }

    showLocations(graph);
    string loc;
    if (!readLine("Location letter: ", loc)) return;
    if (loc.size() != 1 || !graph.isValidLocation(loc[0])) {
        cout << "  Invalid location. Asset not added.\n";
        return;
    }

    string status;
    if (!readLine("Status [Operational]: ", status)) return;
    if (status.empty()) status = "Operational";

    string error;
    if (store.addAsset(id, name, (char)toupper((unsigned char)loc[0]), status, error)) {
        cout << "  Asset " << id << " added to the collection, BST and hash table.\n";
    } else {
        cout << "  " << error << "\n";
    }
}

// 2. Lookup (compares BST and hash)
void lookupAsset(const AssetStore& store) {
    int id;
    if (!readInt("Asset ID to look up: ", 1, 999999, id)) return;

    int bstSteps = 0, hashSteps = 0;
    Asset* fromBST = store.findBST(id, bstSteps);
    Asset* fromHash = store.findHash(id, hashSteps);

    cout << "\nBST lookup:  ";
    if (fromBST) { cout << "found\n"; printAssetHeader(); printAssetRow(*fromBST); }
    else cout << "not found\n";
    cout << "  BST steps (nodes visited): " << bstSteps << "\n";

    cout << "\nHash lookup: ";
    if (fromHash) { cout << "found\n"; printAssetHeader(); printAssetRow(*fromHash); }
    else cout << "not found\n";
    cout << "  Hash steps (chain nodes checked): " << hashSteps << "\n";

    if (fromBST != nullptr && fromBST == fromHash) {
        cout << "\nBoth indexes returned the SAME asset record.\n";
    } else if (fromBST == nullptr && fromHash == nullptr) {
        cout << "\nNeither index has this ID.\n";
    }
}

// 4. Request entry
void requestEntry(const AssetStore& store, RequestHeap& heap) {
    int assetId, urgency;
    if (!readInt("Asset ID for the request: ", 1, 999999, assetId)) return;
    if (!readInt("Urgency (1 = lowest, 5 = highest): ", 1, 5, urgency)) return;
    string message;
    submitRequest(store, heap, assetId, urgency, message);
    cout << "  " << message << "\n";
}

// 5. Queue preview
void queuePreview(const AssetStore& store, const RequestHeap& heap) {
    if (heap.isEmpty()) { cout << "No pending requests.\n"; return; }
    vector<Request> order = heap.sortedCopy();
    cout << "Pending requests in dispatch order (" << order.size() << "):\n";
    cout << left << setw(7) << "Order" << setw(9) << "Request" << setw(8) << "Asset"
         << setw(9) << "Urgency" << setw(9) << "Arrival" << setw(18) << "Asset name"
         << "Location\n";
    cout << string(70, '-') << "\n";
    for (size_t i = 0; i < order.size(); i++) {
        const Request& r = order[i];
        Asset* a = store.findHash(r.assetId);
        cout << left << setw(7) << i + 1 << setw(9) << ("R" + to_string(r.requestId))
             << setw(8) << r.assetId << setw(9) << r.urgency << setw(9) << r.arrival
             << setw(18) << (a ? a->name : "?") << (a ? string(1, a->location) : "?") << "\n";
    }
}

// 6. Route preview (does NOT remove the request)
void routePreview(const AssetStore& store, const Graph& graph, const RequestHeap& heap) {
    if (heap.isEmpty()) { cout << "No pending requests to preview.\n"; return; }

    const Request& next = heap.peek();
    Asset* a = store.findHash(next.assetId);
    if (a == nullptr) { cout << "  The asset of the next request was not found.\n"; return; }

    cout << "Next request: R" << next.requestId << " (urgency " << next.urgency
         << ") for asset " << a->id << " " << a->name << " at "
         << a->location << " (" << graph.locationName(a->location) << ")\n";

    showLocations(graph);
    char depot;
    if (!readDepot(graph, depot)) return;

    vector<char> path;
    if (graph.findRoute(depot, a->location, path)) {
        cout << "Route found:\n";
        printRoute(graph, path);
    } else {
        cout << "  UNREACHABLE: there is no road path from " << depot << " ("
             << graph.locationName(depot) << ") to " << a->location << " ("
             << graph.locationName(a->location) << ").\n";
        cout << "  The request stays PENDING in the queue.\n";
    }
}

// 7. Dispatch the highest-priority REACHABLE request
void dispatchRequest(const AssetStore& store, const Graph& graph, RequestHeap& heap) {
    if (heap.isEmpty()) { cout << "No pending requests to dispatch.\n"; return; }

    showLocations(graph);
    char depot;
    if (!readDepot(graph, depot)) return;

    vector<Request> skipped;   // unreachable requests we must put back
    bool dispatched = false;

    while (!heap.isEmpty()) {
        Request r = heap.peek();
        Asset* a = store.findHash(r.assetId);
        vector<char> path;

        if (a != nullptr && graph.findRoute(depot, a->location, path)) {
            heap.pop();                   // remove from the heap
            a->status = "Dispatched";     // updates the shared record (both indexes see it)
            cout << "DISPATCHED request R" << r.requestId << " (urgency " << r.urgency
                 << ") for asset " << a->id << " " << a->name << ".\n";
            printRoute(graph, path);
            int s1, s2;
            Asset* viaBST = store.findBST(a->id, s1);
            Asset* viaHash = store.findHash(a->id, s2);
            cout << "  Status via BST:  " << viaBST->status << "\n";
            cout << "  Status via Hash: " << viaHash->status << "\n";
            dispatched = true;
            break;
        } else {
            cout << "Request R" << r.requestId << " (asset " << r.assetId << " at "
                 << (a ? string(1, a->location) : "?")
                 << ") is UNREACHABLE from " << depot
                 << ". It stays pending; trying the next request.\n";
            skipped.push_back(r);
            heap.pop();
        }
    }

    // Put the unreachable requests back (their urgency and arrival are unchanged)
    for (size_t i = 0; i < skipped.size(); i++) heap.push(skipped[i]);

    if (!dispatched) cout << "No reachable request could be dispatched.\n";
}

// ============================================================
//  Main
// ============================================================

void printMenu() {
    cout << "\n=== SMART CITY MENU ===\n"
         << "1. Asset entry\n"
         << "2. Lookup (BST vs Hash)\n"
         << "3. Ordered listing (BST in-order)\n"
         << "4. Request entry\n"
         << "5. Queue preview\n"
         << "6. Route preview\n"
         << "7. Dispatch\n"
         << "8. Sorted report\n"
         << "9. Hash table view (collisions)\n"
         << "0. Exit\n";
}

int main(int argc, char* argv[]) {
    string dataDir = "data";
    if (argc > 1) dataDir = argv[1];

    // These objects live on the stack, so they are cleaned up automatically
    // when main() ends (their destructors free all heap memory).
    AssetStore store;
    Graph graph;
    RequestHeap heap;

    cout << "Group 3 - Public Facility Maintenance\n";
    cout << "Loading data from '" << dataDir << "'...\n";

    int nLoc = loadLocations(dataDir + "/locations.txt", graph);
    int nLink = loadLinks(dataDir + "/links.txt", graph);
    int nAsset = loadAssets(dataDir + "/assets.txt", store, graph);
    int nReq = loadRequests(dataDir + "/requests.txt", store, heap);

    cout << "Loaded " << nLoc << " locations, " << nLink << " links, "
         << nAsset << " assets, " << nReq << " requests.\n";

    int choice;
    while (true) {
        printMenu();
        if (!readInt("> ", 0, 9, choice)) break;   // input closed
        cout << "\n";
        if (choice == 0) { cout << "Goodbye!\n"; break; }

        switch (choice) {
            case 1: assetEntry(store, graph); break;
            case 2: lookupAsset(store); break;
            case 3: store.printInOrder(); break;
            case 4: requestEntry(store, heap); break;
            case 5: queuePreview(store, heap); break;
            case 6: routePreview(store, graph, heap); break;
            case 7: dispatchRequest(store, graph, heap); break;
            case 8: store.printSortedReport(); break;
            case 9: store.printHashTable(); break;
        }
    }
    return 0;
}
