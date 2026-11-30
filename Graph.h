#ifndef GRAPH_H
#define GRAPH_H

#include <string>
#include <unordered_map>
#include <vector>

class Graph {
public:
    struct Edge {
        std::string destination;
        int distance;
    };

    struct PathResult {
        bool reachable;
        int distance;
        std::vector<std::string> path;
    };

    bool addLocation(const std::string& location);
    bool hasLocation(const std::string& location) const;
    bool addRoute(const std::string& from, const std::string& to, int distance);
    void display() const;
    std::vector<std::string> breadthFirstSearch(const std::string& start) const;
    std::vector<std::string> depthFirstSearch(const std::string& start) const;
    PathResult shortestPath(const std::string& start,
                            const std::string& destination) const;
    std::size_t locationCount() const;
    std::size_t routeCount() const;
    std::vector<std::string> getLocations() const;

private:
    std::unordered_map<std::string, std::vector<Edge> > adjacencyList_;
};

#endif
