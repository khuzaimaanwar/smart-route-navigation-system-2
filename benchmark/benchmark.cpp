#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <random>
#include <chrono>
#include <limits>
#include <algorithm>
#include <functional>
using namespace std;

const long long INF = numeric_limits<long long>::max();
typedef vector<vector<long long>> Matrix;
typedef vector<vector<pair<int, long long>>> List;

vector<long long> matrixDijkstra(const Matrix& g, int s) {
    int n = g.size();
    vector<long long> dist(n, INF);
    vector<bool> visited(n, false);
    dist[s] = 0;
    for (int c = 0; c < n; c++) {
        int u = -1;
        for (int i = 0; i < n; i++)
            if (!visited[i] && (u == -1 || dist[i] < dist[u])) u = i;
        if (u == -1 || dist[u] == INF) break;
        visited[u] = true;
        for (int v = 0; v < n; v++)
            if (g[u][v] != INF && dist[u] + g[u][v] < dist[v])
                dist[v] = dist[u] + g[u][v];
    }
    return dist;
}

vector<long long> linearDijkstra(const List& g, int s) {
    int n = g.size();
    vector<long long> dist(n, INF);
    vector<bool> visited(n, false);
    dist[s] = 0;
    for (int c = 0; c < n; c++) {
        int u = -1;
        for (int i = 0; i < n; i++)
            if (!visited[i] && (u == -1 || dist[i] < dist[u])) u = i;
        if (u == -1 || dist[u] == INF) break;
        visited[u] = true;
        for (const auto& e : g[u])
            if (dist[u] + e.second < dist[e.first])
                dist[e.first] = dist[u] + e.second;
    }
    return dist;
}

vector<long long> heapDijkstra(const List& g, int s) {
    vector<long long> dist(g.size(), INF);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>,
                   greater<pair<long long, int>>> heap;
    dist[s] = 0;
    heap.push({0, s});
    while (!heap.empty()) {
        long long d = heap.top().first;
        int u = heap.top().second;
        heap.pop();
        if (d > dist[u]) continue;
        for (const auto& e : g[u])
            if (dist[u] + e.second < dist[e.first]) {
                dist[e.first] = dist[u] + e.second;
                heap.push({dist[e.first], e.first});
            }
    }
    return dist;
}

// average time of 5 runs, in milliseconds
template <class F>
double timeIt(F run, vector<long long>& result) {
    double total = 0;
    for (int i = 0; i < 5; i++) {
        auto start = chrono::steady_clock::now();
        result = run();
        auto end = chrono::steady_clock::now();
        total += chrono::duration<double, milli>(end - start).count();
    }
    return total / 5;
}

int main() {
    ofstream file("results/benchmark_results.csv");
    if (!file) {
        cout << "Cannot open results folder. Run from the project folder.\n";
        return 1;
    }
    string header = "type,cities,roads,matrix_ms,list_linear_ms,list_heap_ms\n";
    file << header;
    cout << header;

    mt19937 rng(42);  // fixed seed: same test data every run
    for (string type : {"sparse", "dense"}) {
        for (int n : {100, 500, 1000, 2000, 5000}) {
            long long m = type == "sparse" ? 4LL * n : 1LL * n * n / 8;
            Matrix mat(n, vector<long long>(n, INF));
            List list(n);
            auto addRoad = [&](int u, int v) {
                long long w = rng() % 1000 + 1;
                mat[u][v] = min(mat[u][v], w);
                mat[v][u] = min(mat[v][u], w);
                list[u].push_back({v, w});
                list[v].push_back({u, w});
            };
            for (int i = 1; i < n; i++) addRoad(i, rng() % i);  // connected
            for (long long i = n - 1; i < m; i++) {
                int u = rng() % n, v = rng() % n;
                addRoad(u, v);
            }

            vector<long long> a, b, c;
            double t1 = timeIt([&] { return matrixDijkstra(mat, 0); }, a);
            double t2 = timeIt([&] { return linearDijkstra(list, 0); }, b);
            double t3 = timeIt([&] { return heapDijkstra(list, 0); }, c);
            if (a != b || b != c) {
                cout << "ERROR: results do not match!\n";
                return 1;
            }
            string row = type + "," + to_string(n) + "," + to_string(m) + "," +
                         to_string(t1) + "," + to_string(t2) + "," + to_string(t3) + "\n";
            file << row;
            cout << row << flush;
        }
    }
    cout << "Saved to results/benchmark_results.csv\n";
}