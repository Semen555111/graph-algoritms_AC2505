
#pragma once

#include <limits>
#include <tuple>
#include <vector>

using Edges = std::vector<std::tuple<int, int, int>>;
constexpr long long INF = std::numeric_limits<long long>::max() / 4;

struct PathResult {
    std::vector<int> path;
    long long distance = INF;
};

namespace dijkstra {
    PathResult shortestPaths(int, const Edges&, int, int);
}

namespace bellman_ford {
    PathResult shortestPaths(int, const Edges&, int, int);
}

namespace floyd_warshall {
    PathResult shortestPaths(int, const Edges&, int, int);
}

namespace levit {
    PathResult shortestPaths(int, const Edges&, int, int);
}

namespace johnson {
    PathResult shortestPaths(int, const Edges&, int, int);
}