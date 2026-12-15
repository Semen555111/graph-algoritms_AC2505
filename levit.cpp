#include "shortest_path.h"
#include <vector>
#include <queue>
#include <limits>
#include <utility>
#include <algorithm>

namespace levit {

    PathResult shortestPaths(
        int vertexCount,
        const Edges& edges,
        int startVertex,
        int finishVertex
    ) {
        const long long INF =
            std::numeric_limits<long long>::max() / 4;

        if (startVertex == finishVertex)
            return {{startVertex}, 0};

        std::vector<std::vector<std::pair<int, int>>> graph(vertexCount);

        for (const auto& [fromVertex, toVertex, weight] : edges) {
            graph[fromVertex].push_back({toVertex, weight});
        }

        std::vector<long long> distance(vertexCount, INF);
        std::vector<int> vertexState(vertexCount, 0);
        std::vector<int> previousVertex(vertexCount, -1);

        std::queue<int> mainQueue;
        std::queue<int> urgentQueue;

        distance[startVertex] = 0;
        vertexState[startVertex] = 1;
        mainQueue.push(startVertex);

        while (!mainQueue.empty() || !urgentQueue.empty()) {
            int currentVertex;

            if (!urgentQueue.empty()) {
                currentVertex = urgentQueue.front();
                urgentQueue.pop();
            }
            else {
                currentVertex = mainQueue.front();
                mainQueue.pop();
            }

            vertexState[currentVertex] = 2;

            for (const auto& [neighborVertex, edgeWeight] : graph[currentVertex]) {
                long long newDistance =
                    distance[currentVertex] + edgeWeight;

                if (newDistance >= distance[neighborVertex])
                    continue;

                distance[neighborVertex] = newDistance;
                previousVertex[neighborVertex] = currentVertex;

                if (vertexState[neighborVertex] == 0) {
                    mainQueue.push(neighborVertex);
                    vertexState[neighborVertex] = 1;
                }
                else if (vertexState[neighborVertex] == 2) {
                    urgentQueue.push(neighborVertex);
                    vertexState[neighborVertex] = 1;
                }
            }
        }

        if (distance[finishVertex] == INF)
            return {};

        std::vector<int> path;

        for (int vertex = finishVertex; vertex != -1;
             vertex = previousVertex[vertex]) {
            path.push_back(vertex);
        }

        std::reverse(path.begin(), path.end());

        return {path, distance[finishVertex]};
    }

}
