
#include <iostream>
#include <vector>
using namespace std;

class Graph {
    vector<vector<int>> adj;
    bool visited[6] = {false};

    void DFS(int node) {
        visited[node] = true;

        cout << "Computer " << node + 1 << " ";

        for (int next : adj[node]) {
            if (!visited[next]) {
                DFS(next);
            }
        }
    }

public:
    Graph() {
        adj.resize(6);
    }

    void addConnection(int a, int b) {
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    void startDFS(int start) {
        DFS(start);
    }
};

int main() {
    Graph g;

    g.addConnection(0, 1);
    g.addConnection(0, 2);
    g.addConnection(1, 3);
    g.addConnection(2, 4);
    g.addConnection(4, 5);

    cout << "Computer Network DFS:\n";
    g.startDFS(0);

    return 0;
}
