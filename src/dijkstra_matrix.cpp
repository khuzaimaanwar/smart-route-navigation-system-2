
#include <iostream>
#include <vector>
#include <limits>
#include <algorithm>
using namespace std;

const long long INF = numeric_limits<long long>::max();

int main() {
    int n, m;

    cout << "Enter number of cities and roads: ";
    cin >> n >> m;

    if (n <= 0 || m < 0) {
        cout << "Invalid input.\n";
        return 1;
    }

    vector<vector<long long>> graph(
        n, vector<long long>(n, INF)
    );

    for (int i = 0; i < n; i++)
        graph[i][i] = 0;

    cout << "Enter roads (city1 city2 distance):\n";

    for (int i = 0; i < m; i++) {
        int u, v;
        long long w;
        cin >> u >> v >> w;

        if (u < 0 || u >= n || v < 0 || v >= n || w < 0) {
            cout << "Invalid road data.\n";
            return 1;
        }

        graph[u][v] = min(graph[u][v], w);
        graph[v][u] = min(graph[v][u], w);
    }

    int source, destination;

    cout << "Enter source and destination: ";
    cin >> source >> destination;

    if (source < 0 || source >= n ||
        destination < 0 || destination >= n) {
        cout << "Invalid city.\n";
        return 1;
    }

    vector<long long> dist(n, INF);
    vector<int> parent(n, -1);
    vector<bool> visited(n, false);

    dist[source] = 0;

    // Dijkstra using Adjacency Matrix
    for (int count = 0; count < n; count++) {
        int u = -1;

        for (int i = 0; i < n; i++) {
            if (!visited[i] &&
                (u == -1 || dist[i] < dist[u])) {
                u = i;
            }
        }

        if (u == -1 || dist[u] == INF)
            break;

        visited[u] = true;

        for (int v = 0; v < n; v++) {
            if (!visited[v] &&
                graph[u][v] != INF &&
                dist[u] <= INF - graph[u][v]) {

                long long newDist = dist[u] + graph[u][v];

                if (newDist < dist[v]) {
                    dist[v] = newDist;
                    parent[v] = u;
                }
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

    for (int i = 0; i < (int)path.size(); i++) {
        cout << path[i];
        if (i != (int)path.size() - 1)
            cout << " -> ";
    }

    cout << "\n";

    return 0;
}
