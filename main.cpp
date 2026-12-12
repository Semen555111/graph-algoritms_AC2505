
#include "shortest_path.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

void compareAlgorithms(int n, const Edges& edges, int start, int finish);

bool readGraph(const string& filename, int& n, Edges& edges) {
    ifstream file(filename);
    int m, oldStart;

    if (!(file >> n >> m >> oldStart) || n <= 0 ||
        m < 0 || oldStart < 0 || oldStart >= n)
        return false;

    edges.clear();

    for (int i = 0; i < m; ++i) {
        int u, v, w;

        if (!(file >> u >> v >> w) ||
            u < 0 || u >= n || v < 0 || v >= n || w < 0)
            return false;

        edges.emplace_back(u, v, w);
    }

    string extra;
    return !(file >> extra);
}

int readVertex(const string& name, int n) {
    while (true) {
        cout << name << " (0.." << n - 1 << "): ";

        string line;
        if (!getline(cin, line))
            return -1;

        istringstream input(line);
        int vertex;
        string extra;

        if (input >> vertex && !(input >> extra) &&
            vertex >= 0 && vertex < n)
            return vertex;

        cout << "Invalid vertex! Try again.\n";
    }
}

int main(int argc, char* argv[]) {
    vector<string> files = {
        "directed_large_weights.txt",
        "directed_many_vertices.txt",
        "directed_dense_edges.txt",
        "directed_acyclic_dag.txt",
        "directed_one_way_components.txt"
    };

    if (argc > 1)
        files.assign(argv + 1, argv + argc);

    for (const string& filename : files) {
        int n;
        Edges edges;

        if (!readGraph(filename, n, edges)) {
            cerr << "Cannot read graph: " << filename << '\n';
            continue;
        }

        cout << "\n-----------------------------\n";
        cout << "FILE=" << filename
             << " V=" << n
             << " E=" << edges.size() << '\n';

        int start = readVertex("Enter START vertex", n);
        if (start == -1) return 1;

        int finish = readVertex("Enter END vertex", n);
        if (finish == -1) return 1;

        cout << "\nSTART=" << start
             << " END=" << finish << '\n';

        compareAlgorithms(n, edges, start, finish);
    }

    return 0;
}
