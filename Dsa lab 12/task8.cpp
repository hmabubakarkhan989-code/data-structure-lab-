
#include <iostream>
#include <vector>
using namespace std;

class Graph {
    vector<vector<int>> adj;
    bool visited[7] = {false};

    void dfs(int node) {
        visited[node] = true;

        cout << node + 1 << " ";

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

    void addRoad(int a, int b) {
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    void findNetworks() {
        int count = 0;

        for (int i = 0; i < 7; i++) {
            if (!visited[i]) {
                count++;

                cout << "Network " << count << ": ";
                dfs(i);
                cout << endl;
            }
        }

        cout << "Total Networks: " << count;
    }
};

int main() {
    Graph g;

    g.addRoad(0, 1);
    g.addRoad(2, 3);
    g.addRoad(3, 4);
    g.addRoad(5, 6);

    g.findNetworks();

    return 0;
}
