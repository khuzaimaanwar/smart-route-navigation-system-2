#include <iostream>
#include <vector>
#include <limits>
#include <algorithm>
#include <queue>
#include <functional>
using namespace std;

const long long INF = numeric_limits<long long>::max();

int main() {
    int n, m;
    cout << "Enter number of cities and roads: ";
    if (!(cin >> n >> m) || n <= 0 || m < 0) {
        cout << "Invalid input.\n";
        return 1;
    }

    // graph[u] stores pairs of (neighbour, distance)
    vector<vector<pair<int, long long>>> graph(n);

    cout << "Enter roads (city1 city2 distance):\n";
    for (int i = 0; i < m; i++) {
        int u, v;
        long long w;
        if (!(cin >> u >> v >> w) || u < 0 || u >= n || v < 0 || v >= n || w < 0) {
            cout << "Invalid road data.\n";
            return 1;
        }
        graph[u].push_back({v, w});
        graph[v].push_back({u, w});
    }

    int source, destination;
    cout << "Enter source and destination: ";
    if (!(cin >> source >> destination) || source < 0 || source >= n ||
        destination < 0 || destination >= n) {
        cout << "Invalid city.\n";
        return 1;
    }

    vector<long long> dist(n, INF);
    vector<int> parent(n, -1);
    dist[source] = 0;

    // Dijkstra using Adjacency List + Min Heap
    // heap stores pairs of (distance, city), smallest distance on top
    priority_queue<pair<long long, int>,
                   vector<pair<long long, int>>,
                   greater<pair<long long, int>>> heap;
    heap.push({0, source});

    while (!heap.empty()) {
        long long d = heap.top().first;
        int u = heap.top().second;
        heap.pop();

        if (d > dist[u])   // old entry, skip it
            continue;

        for (const auto& road : graph[u]) {
            int v = road.first;
            long long w = road.second;
            if (dist[u] <= INF - w && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
                heap.push({dist[v], v});
            }
        }
    }

    if (dist[destination] == INF) {
        cout << "No route exists.\n";
        return 0;
    }

    cout << "\nShortest distance: " << dist[destination] << "\n";

    vector<int> path;
    for (int v = destination; v != -1; v = parent[v])
        path.push_back(v);
    reverse(path.begin(), path.end());

    cout << "Shortest route: ";
    for (size_t i = 0; i < path.size(); i++) {
        if (i > 0) cout << " -> ";
        cout << path[i];
    }
    cout << "\n";
    return 0;
}
