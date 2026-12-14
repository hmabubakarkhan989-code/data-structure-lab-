#include <iostream>
#include <vector>
using namespace std;

class Graph {
private:
    vector<int> adj[6];

public:
    void addEdge(int u, int v) {
        adj[u].push_back(v);
    }

    void displayGraph() {
        cout << "DAG Connections:" << endl;

        for (int i = 0; i < 6; i++) {
            cout << i << " -> ";

            for (int next : adj[i]) {
                cout << next << " ";
            }

            cout << endl;
        }
    }
};

int main() {
    Graph g;

    g.addEdge(0, 1);
    g.addEdge(0, 2);
    g.addEdge(1, 3);
    g.addEdge(2, 3);
    g.addEdge(3, 4);
    g.addEdge(3, 5);

    g.displayGraph();

    return 0;
}
