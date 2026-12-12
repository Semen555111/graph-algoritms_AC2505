
#include "shortest_path.h"
#include <algorithm>
#include <chrono>
#include <exception>
#include <iomanip>
#include <iostream>

using namespace std;

struct Algorithm {
    const char* name;
    PathResult (*run)(int, const Edges&, int, int);
};

bool validResult(const PathResult& r, int n, const Edges& edges,
                 int start, int finish) {
    if (r.path.empty())
        return start != finish && r.distance == INF;

    if (r.path.front() != start || r.path.back() != finish ||
        r.path.size() > static_cast<size_t>(n))
        return false;

    long long sum = 0;

    for (size_t i = 1; i < r.path.size(); ++i) {
        int u = r.path[i - 1], v = r.path[i];

        if (u < 0 || u >= n || v < 0 || v >= n)
            return false;

        long long w = INF;

        for (const auto& [a, b, weight] : edges)
            if (a == u && b == v)
                w = min(w, (long long)weight);

        if (w == INF || sum > INF - w)
            return false;

        sum += w;
    }

    return sum == r.distance;
}

void compareAlgorithms(int n, const Edges& edges,
                       int start, int finish) {

    const Algorithm algorithms[] = {
#if defined(ONLY_DIJKSTRA)
        {"Dijkstra", dijkstra::shortestPaths}
#elif defined(ONLY_BELLMAN)
        {"Bellman-Ford", bellman_ford::shortestPaths}
#elif defined(ONLY_FLOYD)
        {"Floyd-Warshall", floyd_warshall::shortestPaths}
#elif defined(ONLY_LEVIT)
        {"Levit", levit::shortestPaths}
#elif defined(ONLY_JOHNSON)
        {"Johnson", johnson::shortestPaths}
#else
        {"Dijkstra", dijkstra::shortestPaths},
        {"Bellman-Ford", bellman_ford::shortestPaths},
        {"Floyd-Warshall", floyd_warshall::shortestPaths},
        {"Levit", levit::shortestPaths},
        {"Johnson", johnson::shortestPaths}
#endif
    };

    bool hasReference = false;
    long long reference = INF;

    for (const auto& algorithm : algorithms) {
        try {
            auto begin = chrono::steady_clock::now();

            PathResult r = algorithm.run(n, edges, start, finish);

            auto end = chrono::steady_clock::now();

            double ms = chrono::duration<double, milli>(
                end - begin
            ).count();

            cout << left << setw(16) << algorithm.name
                 << " ALGO_MS=" << fixed << setprecision(4) << ms;

            if (!validResult(r, n, edges, start, finish)) {
                cout << " INVALID_RESULT\n";
                continue;
            }

            if (!hasReference) {
                reference = r.distance;
                hasReference = true;
                cout << " BASELINE";
            } else {
                cout << (r.distance == reference ? " MATCH" : " MISMATCH");
            }

            if (r.path.empty()) {
                cout << " PATH=NONE WEIGHT=INF\n";
                continue;
            }

            cout << " PATH=";

            for (size_t i = 0; i < r.path.size(); ++i) {
                if (i) cout << "->";
                cout << r.path[i];
            }

            cout << " WEIGHT=" << r.distance << '\n';

        } catch (const exception& e) {
            cout << algorithm.name << " ERROR=" << e.what() << '\n';
        }
    }
}