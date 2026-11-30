#include "Graph.h"

#include <algorithm>
#include <functional>
#include <iostream>
#include <limits>
#include <queue>
#include <set>

bool Graph::addLocation(const std::string& location) {
    return adjacencyList_.insert(std::make_pair(location, std::vector<Edge>())).second;
}

bool Graph::hasLocation(const std::string& location) const {
    return adjacencyList_.find(location) != adjacencyList_.end();
}

bool Graph::addRoute(const std::string& from, const std::string& to, int distance) {
    if (!hasLocation(from) || !hasLocation(to) || from == to || distance <= 0) {
        return false;
    }
    for (std::vector<Edge>::const_iterator it = adjacencyList_.at(from).begin();
         it != adjacencyList_.at(from).end(); ++it) {
        if (it->destination == to) {
            return false;
        }
    }
    adjacencyList_[from].push_back(Edge{to, distance});
    adjacencyList_[to].push_back(Edge{from, distance});
    return true;
}

void Graph::display() const {
    if (adjacencyList_.empty()) {
        std::cout << "No locations have been added.\n";
        return;
    }
    std::vector<std::string> locations = getLocations();
    for (std::vector<std::string>::const_iterator it = locations.begin();
         it != locations.end(); ++it) {
        std::cout << *it << " -> ";
        const std::vector<Edge>& edges = adjacencyList_.at(*it);
        if (edges.empty()) {
            std::cout << "(no routes)";
        }
        for (std::vector<Edge>::const_iterator edge = edges.begin();
             edge != edges.end(); ++edge) {
            std::cout << edge->destination << " (" << edge->distance << ")";
            if (edge + 1 != edges.end()) {
                std::cout << ", ";
            }
        }
        std::cout << '\n';
    }
}

std::vector<std::string> Graph::breadthFirstSearch(
    const std::string& start) const {
    std::vector<std::string> traversal;
    if (!hasLocation(start)) {
        return traversal;
    }
    std::queue<std::string> pending;
    std::set<std::string> visited;
    pending.push(start);
    visited.insert(start);
    while (!pending.empty()) {
        const std::string current = pending.front();
        pending.pop();
        traversal.push_back(current);
        const std::vector<Edge>& edges = adjacencyList_.at(current);
        for (std::vector<Edge>::const_iterator it = edges.begin();
             it != edges.end(); ++it) {
            if (visited.insert(it->destination).second) {
                pending.push(it->destination);
            }
        }
    }
    return traversal;
}

std::vector<std::string> Graph::depthFirstSearch(
    const std::string& start) const {
    std::vector<std::string> traversal;
    if (!hasLocation(start)) {
        return traversal;
    }
    std::set<std::string> visited;
    std::function<void(const std::string&)> visit =
        [&](const std::string& current) {
            visited.insert(current);
            traversal.push_back(current);
            const std::vector<Edge>& edges = adjacencyList_.at(current);
            for (std::vector<Edge>::const_iterator it = edges.begin();
                 it != edges.end(); ++it) {
                if (visited.find(it->destination) == visited.end()) {
                    visit(it->destination);
                }
            }
        };
    visit(start);
    return traversal;
}

Graph::PathResult Graph::shortestPath(
    const std::string& start, const std::string& destination) const {
    PathResult result;
    result.reachable = false;
    result.distance = 0;
    if (!hasLocation(start) || !hasLocation(destination)) {
        return result;
    }

    typedef std::pair<int, std::string> QueueEntry;
    std::priority_queue<QueueEntry, std::vector<QueueEntry>,
                        std::greater<QueueEntry> > frontier;
    std::unordered_map<std::string, int> distances;
    std::unordered_map<std::string, std::string> previous;
    const int infinity = std::numeric_limits<int>::max();
    for (std::unordered_map<std::string, std::vector<Edge> >::const_iterator it =
             adjacencyList_.begin(); it != adjacencyList_.end(); ++it) {
        distances[it->first] = infinity;
    }
    distances[start] = 0;
    frontier.push(std::make_pair(0, start));

    while (!frontier.empty()) {
        const QueueEntry current = frontier.top();
        frontier.pop();
        if (current.first != distances[current.second]) {
            continue;
        }
        if (current.second == destination) {
            break;
        }
        const std::vector<Edge>& edges = adjacencyList_.at(current.second);
        for (std::vector<Edge>::const_iterator it = edges.begin();
             it != edges.end(); ++it) {
            if (current.first <= infinity - it->distance &&
                current.first + it->distance < distances[it->destination]) {
                distances[it->destination] = current.first + it->distance;
                previous[it->destination] = current.second;
                frontier.push(std::make_pair(distances[it->destination],
                                             it->destination));
            }
        }
    }
    if (distances[destination] == infinity) {
        return result;
    }

    result.reachable = true;
    result.distance = distances[destination];
    for (std::string current = destination;; current = previous[current]) {
        result.path.push_back(current);
        if (current == start) {
            break;
        }
    }
    std::reverse(result.path.begin(), result.path.end());
    return result;
}

std::size_t Graph::locationCount() const { return adjacencyList_.size(); }

std::size_t Graph::routeCount() const {
    std::size_t edgeCount = 0;
    for (std::unordered_map<std::string, std::vector<Edge> >::const_iterator it =
             adjacencyList_.begin(); it != adjacencyList_.end(); ++it) {
        edgeCount += it->second.size();
    }
    return edgeCount / 2;
}

std::vector<std::string> Graph::getLocations() const {
    std::vector<std::string> locations;
    for (std::unordered_map<std::string, std::vector<Edge> >::const_iterator it =
             adjacencyList_.begin(); it != adjacencyList_.end(); ++it) {
        locations.push_back(it->first);
    }
    std::sort(locations.begin(), locations.end());
    return locations;
}
