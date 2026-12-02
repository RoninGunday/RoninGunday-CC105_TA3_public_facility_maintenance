// Graph.cpp
#include "Graph.h"
#include <queue>
#include <algorithm>
#include <cctype>

using namespace std;

Graph::Graph() : names(26), exists(26, false), adj(26), locations(0), links(0) {}

static int toIndex(char c) {
    return toupper((unsigned char)c) - 'A';
}

bool Graph::isValidLocation(char letter) const {
    int i = toIndex(letter);
    return i >= 0 && i < 26 && exists[i];
}

string Graph::locationName(char letter) const {
    if (!isValidLocation(letter)) return "Unknown";
    return names[toIndex(letter)];
}

int Graph::locationCount() const { return locations; }
int Graph::linkCount() const { return links; }

bool Graph::addLocation(char letter, const string& name, string& error) {
    int i = toIndex(letter);
    if (i < 0 || i >= 26) { error = "Location must be a letter A-Z."; return false; }
    if (exists[i]) { error = "Location already exists."; return false; }
    names[i] = name;
    exists[i] = true;
    locations++;
    return true;
}

bool Graph::addLink(char a, char b, string& error) {
    if (!isValidLocation(a) || !isValidLocation(b)) {
        error = "Invalid location in link.";
        return false;
    }
    int x = toIndex(a), y = toIndex(b);
    if (x == y) { error = "A road cannot connect a location to itself."; return false; }
    if (find(adj[x].begin(), adj[x].end(), y) != adj[x].end()) {
        error = "Link already exists.";
        return false;
    }
    adj[x].push_back(y);   // two-way: add both directions
    adj[y].push_back(x);
    links++;
    return true;
}

bool Graph::findRoute(char start, char end, vector<char>& path) const {
    path.clear();
    if (!isValidLocation(start) || !isValidLocation(end)) return false;

    int s = toIndex(start);
    int e = toIndex(end);

    vector<bool> visited(26, false);
    vector<int> prev(26, -1);       // predecessor of each location
    queue<int> q;                   // FIFO queue

    visited[s] = true;
    q.push(s);

    while (!q.empty()) {
        int current = q.front();
        q.pop();
        if (current == e) break;    // destination found
        for (size_t i = 0; i < adj[current].size(); i++) {
            int next = adj[current][i];
            if (!visited[next]) {
                visited[next] = true;
                prev[next] = current;
                q.push(next);
            }
        }
    }

    if (!visited[e]) return false;  // never reached: unreachable

    // Rebuild the path backwards using predecessors, then reverse it
    for (int at = e; at != -1; at = prev[at]) {
        path.push_back((char)('A' + at));
    }
    reverse(path.begin(), path.end());
    return true;
}
