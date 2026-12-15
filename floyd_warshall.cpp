#include "shortest_path.h"

#include <vector>

namespace floyd_warshall {

PathResult shortestPaths(int n, const Edges& edges, int start, int finish) {
    std::vector<std::vector<long long>> dist(n, std::vector<long long>(n, INF));
    std::vector<std::vector<int>> next(n, std::vector<int>(n, -1));

    for (int i = 0; i < n; ++i) {
        dist[i][i] = 0;
        next[i][i] = i;
    }

    for (const auto& [u, v, w] : edges) {
        long long weight = static_cast<long long>(w);
        if (weight < dist[u][v]) {
            dist[u][v] = weight;
            next[u][v] = v;
        }
    }

    for (int k = 0; k < n; ++k) {
        for (int i = 0; i < n; ++i) {
            if (dist[i][k] == INF) continue;
            for (int j = 0; j < n; ++j) {
                if (dist[k][j] == INF) continue;
                long long new_w = dist[i][k] + dist[k][j];
                if (new_w < dist[i][j]) {
                    dist[i][j] = new_w;
                    next[i][j] = next[i][k];
                }
            }
        }
    }

    if (dist[start][finish] == INF) return {};

    std::vector<int> path;

    for (int v = start; v != finish; v = next[v][finish])
        path.push_back(v);

    path.push_back(finish);

    return {path, dist[start][finish]};
}

}
