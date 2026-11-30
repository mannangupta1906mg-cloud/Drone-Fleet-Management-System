#include "Routing.h"

Routing::Routing(const Graph& graph) : graph_(graph) {}

Graph::PathResult Routing::findShortestRoute(
    const std::string& from, const std::string& to) const {
    return graph_.shortestPath(from, to);
}
