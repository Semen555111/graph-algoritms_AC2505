#include "shortest_path.h"

#include <vector>

namespace floyd_warshall {

PathResult shortestPaths(int n, const Edges& edges, int start, int finish) {
    int INF_new = std::numeric_limits<int>::max() / 4;
    std::vector<std::vector<int>> dist(n, std::vector<int>(n, INF_new));
    std::vector<std::vector<int>> next(n, std::vector<int>(n, -1));

    for (int i = 0; i < n; ++i) {
        dist[i][i] = 0;
        next[i][i] = i;
    }

    for (const auto& [u, v, w] : edges) {
        int weight = w;
        if (weight < dist[u][v]) {
            dist[u][v] = weight;
            next[u][v] = v;
        }
    }

    for (int k = 0; k < n; ++k) {
        for (int i = 0; i < n; ++i) {
            if (dist[i][k] == INF_new) continue;
            for (int j = 0; j < n; ++j) {
                if (dist[k][j] == INF_new) continue;
                int new_w = dist[i][k] + dist[k][j];
                if (new_w < dist[i][j]) {
                    dist[i][j] = new_w;
                    next[i][j] = next[i][k];
                }
            }
        }
    }

    if (dist[start][finish] == INF_new) return {};

    std::vector<int> path;
    path.reserve(n);
    
    for (int v = start; v != finish; v = next[v][finish])
        path.push_back(v);

    path.push_back(finish);

    return {path, dist[start][finish]};
}

}
