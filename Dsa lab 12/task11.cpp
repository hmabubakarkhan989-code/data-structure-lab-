
#include <iostream>
#include <vector>
#include <queue>
using namespace std;

class Graph {
    vector<vector<int>> adj;

public:
    Graph() {
        adj.resize(7);
    }

    void addFriend(int a, int b) {
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    void BFS(int start) {
        bool visited[7] = {false};

        queue<int> q;

        visited[start] = true;
        q.push(start);

        while (!q.empty()) {
            int node = q.front();
            q.pop();

            cout << "User " << node + 1 << " ";

            for (int next : adj[node]) {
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

    g.addFriend(0, 1);
    g.addFriend(0, 2);
    g.addFriend(1, 3);
    g.addFriend(1, 4);
    g.addFriend(2, 5);
    g.addFriend(5, 6);

    cout << "BFS Traversal:\n";
    g.BFS(0);

    return 0;
}
