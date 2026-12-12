
#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Graph {
    vector<string> cities;
    vector<vector<int>> adj;

public:
    Graph() {
        cities = {"Islamabad", "Lahore", "Karachi",
                  "Peshawar", "Quetta"};
        adj.resize(5);
    }

    void addRoad(int a, int b) {
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    void display() {
        for (int i = 0; i < 5; i++) {
            cout << cities[i] << " -> ";

            for (int j : adj[i]) {
                cout << cities[j] << " ";
            }

            cout << endl;
        }
    }
};

int main() {
    Graph g;

    g.addRoad(0, 1);
    g.addRoad(0, 3);
    g.addRoad(1, 2);
    g.addRoad(1, 4);

    g.display();

    return 0;
}
