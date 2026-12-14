#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

class Graph {
private:
    vector<int> adj[4];

public:
    void addEdge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void shortestPath(int start, int destination) {
        bool visited[4] = {};
        int parent[4];

        for (int i = 0; i < 4; i++) {
            parent[i] = -1;
        }

        queue<int> q;

        visited[start] = true;
        q.push(start);

        while (!q.empty()) {
            int current = q.front();
            q.pop();

            if (current == destination) {
                break;
            }

            for (int next : adj[current]) {
                if (!visited[next]) {
                    visited[next] = true;
                    parent[next] = current;
                    q.push(next);
                }
            }
        }

        if (!visited[destination]) {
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

        cout << "\nTotal Roads: " << path.size() - 1;
    }
};

int main() {
    Graph g;

    g.addEdge(0, 1);  // A - B
    g.addEdge(1, 2);  // B - C
    g.addEdge(0, 3);  // A - D
    g.addEdge(3, 2);  // D - C

    g.shortestPath(0, 2);

    return 0;
}
