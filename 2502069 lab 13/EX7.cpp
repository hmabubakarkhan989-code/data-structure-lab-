#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <climits>
using namespace std;

class Graph {
private:
    vector<pair<int, int > > adj[4];

public:
    void addEdge(int u, int v, int weight) {
        adj[u].push_back({v, weight});
        adj[v].push_back({u, weight});
    }

    void shortestPath(int start, int destination) {
        int dist[4];
        int parent[4];

        for (int i = 0; i < 4; i++) {
            dist[i] = INT_MAX;
            parent[i] = -1;
        }

        priority_queue<
            pair<int, int>,
            vector<pair<int, int > >,
            greater<pair<int, int > >
        > pq;

        dist[start] = 0;
        pq.push({0, start});

        while (!pq.empty()) {
            int currentDist = pq.top().first;
            int current = pq.top().second;

            pq.pop();

            if (currentDist > dist[current]) {
                continue;
            }

            for (auto edge : adj[current]) {
                int next = edge.first;
                int weight = edge.second;

                int newDist = currentDist + weight;

                if (newDist < dist[next]) {
                    dist[next] = newDist;
                    parent[next] = current;

                    pq.push({newDist, next});
                }
            }
        }

        if (dist[destination] == INT_MAX) {
            cout << "No path found!";
            return;
        }

        vector<int> path;

        for (int v = destination; v != -1; v = parent[v]) {
            path.push_back(v);
        }

        reverse(path.begin(), path.end());

        cout << "Shortest Path: ";

        for (int v : path) {
            cout << char('A' + v) << " ";
        }

        cout << "\nTotal Distance: "
             << dist[destination] << " km";
    }
};

int main() {
    Graph g;

    g.addEdge(0, 1, 5);  // A - B = 5 km
    g.addEdge(1, 2, 4);  // B - C = 4 km
    g.addEdge(0, 3, 3);  // A - D = 3 km
    g.addEdge(3, 2, 2);  // D - C = 2 km
    g.addEdge(1, 3, 2);  // B - D = 2 km

    g.shortestPath(0, 2);

    return 0;
}
