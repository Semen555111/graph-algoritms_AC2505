#include <vector>
#include <tuple>
#include <limits>
#include <queue>
#include <stdexcept>
#include <algorithm>
#include <functional>
#include "shortest_path.h"

namespace johnson {

PathResult shortestPaths(
    int n,
    const Edges& edges,
    int start,
    int finish
) {
    if (start == finish) {
        return {{start}, 0};
    }

    auto bf_edges = edges;

    for (int i = 0; i < n; ++i) {
        bf_edges.emplace_back(n, i, 0);
    }

    std::vector<long long> h(n + 1, INF);
    h[n] = 0;

    for (int i = 0; i < n; ++i) {
        bool updated = false;

        for (const auto& [u, v, w] : bf_edges) {
            if (h[u] != INF && h[u] + w < h[v]) {
                h[v] = h[u] + w;
                updated = true;
            }
        }

        if (!updated) break;
    }

    for (const auto& [u, v, w] : bf_edges) {
        if (h[u] != INF && h[u] + w < h[v]) {
            throw std::invalid_argument(
                "Граф содержит отрицательный цикл!"
            );
        }
    }

    std::vector<std::vector<std::pair<int, long long>>> adj(n);

    for (const auto& [u, v, w] : edges) {
        long long new_w = (long long)w + h[u] - h[v];
        adj[u].push_back({v, new_w});
    }

    std::vector<long long> dist_new(n, INF);
    std::vector<int> parent(n, -1);

    std::priority_queue<
        std::pair<long long, int>,
        std::vector<std::pair<long long, int>>,
        std::greater<>
    > pq;

    dist_new[start] = 0;
    pq.push({0, start});

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();

        if (d > dist_new[u]) continue;
        if (u == finish) break;

        for (const auto& [v, weight] : adj[u]) {
            if (dist_new[u] + weight < dist_new[v]) {
                dist_new[v] = dist_new[u] + weight;
                parent[v] = u;

                pq.push({dist_new[v], v});
            }
        }
    }

    if (dist_new[finish] == INF) {
        return {};
    }

    std::vector<int> path;

    for (int v = finish; v != -1; v = parent[v]) {
        path.push_back(v);
    }

    std::reverse(path.begin(), path.end());

    long long distance =
        dist_new[finish] - h[start] + h[finish];

    return {path, distance};
}

}