
#include <iostream>
#include <vector>
using namespace std;

class Graph {
    vector<vector<int>> adj;
    bool visited[7] = {false};

    void dfs(int node) {
        visited[node] = true;

        cout << "Building " << node + 1 << " ";

        for (int next : adj[node]) {
            if (!visited[next]) {
                dfs(next);
            }
        }
    }

public:
    Graph() {
        adj.resize(7);
    }

    void addPath(int a, int b) {
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    void startDFS(int start) {
        dfs(start);
    }
};

int main() {
    Graph g;

    g.addPath(0, 1);
    g.addPath(0, 2);
    g.addPath(1, 3);
    g.addPath(1, 4);
    g.addPath(2, 5);
    g.addPath(5, 6);

    cout << "DFS Traversal:\n";
    g.startDFS(0);

    return 0;
}
