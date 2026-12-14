#include <iostream>
#include <string>
using namespace std;

class Graph {
private:
    string users[4] = {"Ali", "Ahmed", "Sara", "Bilal"};
    int edges[3][2];
    int edgeCount = 0;

public:
    void addConnection(int u, int v) {
        edges[edgeCount][0] = u;
        edges[edgeCount][1] = v;
        edgeCount++;
    }

    void displayGraph() {
        cout << "All Users:" << endl;

        for (int i = 0; i < 4; i++) {
            cout << users[i] << endl;
        }

        cout << "\nFriendships:" << endl;

        for (int i = 0; i < edgeCount; i++) {
            cout << users[edges[i][0]]
                 << " -- "
                 << users[edges[i][1]] << endl;
        }
    }
};

int main() {
    Graph g;

    g.addConnection(0, 1);
    g.addConnection(0, 2);
    g.addConnection(1, 3);

    g.displayGraph();

    return 0;
}
