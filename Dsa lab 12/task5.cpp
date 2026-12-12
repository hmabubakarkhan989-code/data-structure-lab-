
#include <iostream>
#include <vector>
using namespace std;

class Graph {
    vector<vector<int>> adj;
    bool visited[5] = {false};

    void dfs(int node) {
        visited[node] = true;

        for (int next : adj[node]) {
            if (!visited[next]) {
                dfs(next);
            }
        }
    }

public:
    Graph() {
        adj.resize(5);
    }

    void addRoad(int a, int b) {
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    void checkConnected() {
        dfs(0);

        bool connected = true;

        for (int i = 0; i < 5; i++) {
            if (!visited[i]) {
                connected = false;
            }
        }

        if (connected)
            cout << "Graph is Connected";
        else
            cout << "Graph is Disconnected";
    }
};

int main() {
    Graph g;

    g.addRoad(0, 1);
    g.addRoad(1, 2);
    g.addRoad(2, 3);
    g.addRoad(3, 4);

    g.checkConnected();

    return 0;
}
