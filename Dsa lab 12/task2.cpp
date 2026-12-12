
#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Graph {
    vector<string> buildings;
    vector<vector<int>> adj;

public:
    Graph() {
        buildings = {"Gate", "Library", "Admin", "Lab", "Cafeteria"};
        adj.resize(5);
    }

    void addRoad(int a, int b) {
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    void display() {
        for (int i = 0; i < 5; i++) {
            cout << buildings[i] << " connects to: ";

            for (int j : adj[i]) {
                cout << buildings[j] << " ";
            }

            cout << endl;
        }
    }
};

int main() {
    Graph g;

    g.addRoad(0, 1);
    g.addRoad(0, 2);
    g.addRoad(1, 3);
    g.addRoad(2, 4);
    g.addRoad(3, 4);

    g.display();

    return 0;
}
