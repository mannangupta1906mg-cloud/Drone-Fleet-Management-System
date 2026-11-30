#ifndef ROUTING_H
#define ROUTING_H

#include "Graph.h"

class Routing {
public:
    explicit Routing(const Graph& graph);
    Graph::PathResult findShortestRoute(const std::string& from,
                                        const std::string& to) const;

private:
    const Graph& graph_;
};

#endif
