
#include <iostream>
#include <vector>
using namespace std;

class Graph {
    vector<vector<int>> adj;
    bool visited[8] = {false};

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
        adj.resize(8);
    }

    void addFriend(int a, int b) {
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    void findGroups() {
        int count = 0;

        for (int i = 0; i < 8; i++) {
            if (!visited[i]) {
                count++;

                cout << "Group " << count << ": ";
                dfs(i);
                cout << endl;
            }
        }

        cout << "Total Groups: " << count;
    }
};

int main() {
    Graph g;

    g.addFriend(0, 1);
    g.addFriend(1, 2);

    g.addFriend(3, 4);

    g.addFriend(5, 6);

    // User 8 is alone.

    g.findGroups();

    return 0;
}
