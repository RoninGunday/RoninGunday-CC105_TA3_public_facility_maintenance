// Graph.h - Locations and two-way roads (adjacency list) + BFS route finder
#ifndef GRAPH_H
#define GRAPH_H

#include <string>
#include <vector>

class Graph {
public:
    Graph();

    bool addLocation(char letter, const std::string& name, std::string& error);
    bool addLink(char a, char b, std::string& error);   // two-way road

    bool isValidLocation(char letter) const;
    std::string locationName(char letter) const;
    int locationCount() const;
    int linkCount() const;

    // BFS using a FIFO queue. Fills 'path' with the route (start..end).
    // Returns false if a location is invalid or no route exists.
    bool findRoute(char start, char end, std::vector<char>& path) const;

private:
    std::vector<std::string> names;        // index 0 = 'A', 1 = 'B', ...
    std::vector<bool> exists;
    std::vector< std::vector<int> > adj;   // adjacency list
    int locations;
    int links;
};

#endif
