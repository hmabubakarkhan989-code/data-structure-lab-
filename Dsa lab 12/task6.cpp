
#include <iostream>
#include <vector>
using namespace std;

class Graph {
    vector<vector<int>> adj;
    bool visited[6] = {false};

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
        adj.resize(6);
    }

    void addLink(int a, int b) {
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    void checkNetwork() {
        dfs(0);

        bool connected = true;

        for (int i = 0; i < 6; i++) {
            if (!visited[i])
                connected = false;
        }

        cout << "All routers reachable: ";

        if (connected)
            cout << "YES";
        else
            cout << "NO";
    }
};

int main() {
    Graph g;

    g.addLink(0, 1);
    g.addLink(1, 2);
    g.addLink(2, 3);
    g.addLink(3, 4);

    // Router 6 is isolated.

    g.checkNetwork();

    return 0;
}
