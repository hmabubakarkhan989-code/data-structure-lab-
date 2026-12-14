#include <iostream>
#include <vector>
#include <queue>
using namespace std;

class Graph {
private:
    vector<int> adj[6];

public:
    void addEdge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void BFS(int start) {
        bool visited[6] = {};

        queue<int> q;

        visited[start] = true;
        q.push(start);

        while (!q.empty()) {
            int vertex = q.front();

            q.pop();

            cout << vertex << " ";

            for (int next : adj[vertex]) {
                if (!visited[next]) {
                    visited[next] = true;
                    q.push(next);
                }
            }
        }
    }
};

int main() {
    Graph g;

    g.addEdge(0, 1);
    g.addEdge(0, 2);
    g.addEdge(1, 3);
    g.addEdge(1, 4);
    g.addEdge(2, 5);

    cout << "BFS Traversal: ";

    g.BFS(0);

    return 0;
}
