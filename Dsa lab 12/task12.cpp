
#include <iostream>
#include <vector>
#include <queue>
#include <string>
using namespace std;

class Graph {
    vector<string> departments;
    vector<vector<int>> adj;

public:
    Graph() {
        departments = {
            "Reception",
            "Emergency",
            "OPD",
            "Laboratory",
            "Radiology",
            "Pharmacy",
            "Ward"
        };

        adj.resize(7);
    }

    void addPath(int a, int b) {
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

            cout << departments[node] << endl;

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
    Graph hospital;

    hospital.addPath(0, 1);
    hospital.addPath(0, 2);
    hospital.addPath(1, 3);
    hospital.addPath(1, 4);
    hospital.addPath(2, 5);
    hospital.addPath(3, 6);

    cout << "Hospital Department BFS:\n";

    hospital.BFS(0);

    return 0;
}
