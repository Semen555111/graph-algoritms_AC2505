
#include "shortest_path.h"
#include <algorithm>
#include <functional>
#include <queue>
#include <utility>

namespace dijkstra {

PathResult shortestPaths(int n, const Edges& edges,
                         int start, int finish) {

    std::vector<std::vector<std::pair<int, int>>> graph(n);

    for (const auto& [u, v, w] : edges)
        graph[u].push_back({v, w});

    std::vector<long long> dist(n, INF);
    std::vector<int> parent(n, -1);

    using Node = std::pair<long long, int>;

    std::priority_queue<
        Node, std::vector<Node>, std::greater<Node>
    > pq;

    dist[start] = 0;
    pq.push({0, start});

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();

        if (d != dist[u]) continue;
        if (u == finish) break;

        for (const auto& [v, w] : graph[u]) {
            if (d <= INF - w && d + w < dist[v]) {
                dist[v] = d + w;
                parent[v] = u;
                pq.push({dist[v], v});
            }
        }
    }

    if (dist[finish] == INF) return {};

    std::vector<int> path;

    for (int v = finish; v != -1; v = parent[v])
        path.push_back(v);

    std::reverse(path.begin(), path.end());

    return {path, dist[finish]};
}

}