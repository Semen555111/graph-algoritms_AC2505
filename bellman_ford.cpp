#include "shortest_path.h"

#include <algorithm>

namespace bellman_ford {

PathResult shortestPaths(int n, const Edges& edges, int start, int finish) {
    if (start < 0 || start >= n || finish < 0 || finish >= n) {
        return {};
    }
    if (start == finish) {
        return {{start}, 0};
    }

    std::vector<long long> dist(n, INF);
    std::vector<int> previous(n, -1);
    dist[start] = 0;

    for (int pass = 1; pass < n; ++pass) {
        bool changed = false;
        for (const auto& [u, v, weight] : edges) {
            if (dist[u] != INF && dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                previous[v] = u;
                changed = true;
            }
        }
        if (!changed) break;
    }

    if (dist[finish] == INF) return {};

    std::vector<int> path;
    for (int vertex = finish; vertex != -1 && path.size() < dist.size();
         vertex = previous[vertex]) {
        path.push_back(vertex);
        if (vertex == start) {
            std::reverse(path.begin(), path.end());
            return {path, dist[finish]};
        }
    }
    return {};
}

}
