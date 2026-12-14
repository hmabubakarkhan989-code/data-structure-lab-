#include <iostream>
using namespace std;

class Graph {
private:
    int graph[3][3] = {
        {0, 1, 1},
        {1, 0, 0},
        {1, 0, 0}
    };

    char vertices[3] = {'A', 'B', 'C'};

public:
    void displayGraph() {
        cout << "Adjacency Matrix:" << endl;

        cout << "  ";

        for (int i = 0; i < 3; i++) {
            cout << vertices[i] << " ";
        }

        cout << endl;

        for (int i = 0; i < 3; i++) {
            cout << vertices[i] << " ";

            for (int j = 0; j < 3; j++) {
                cout << graph[i][j] << " ";
            }

            cout << endl;
        }
    }
};

int main() {
    Graph g;

    g.displayGraph();

    return 0;
}
