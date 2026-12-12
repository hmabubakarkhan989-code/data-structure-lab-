
#include <iostream>
using namespace std;

class Graph {
    int matrix[4][4] = {0};

public:
    void addConnection(int a, int b) {
        matrix[a][b] = 1;
        matrix[b][a] = 1;
    }

    void display() {
        cout << "   PC1 PC2 PC3 PC4\n";

        for (int i = 0; i < 4; i++) {
            cout << "PC" << i + 1 << " ";

            for (int j = 0; j < 4; j++) {
                cout << "  " << matrix[i][j];
            }

            cout << endl;
        }
    }
};

int main() {
    Graph g;

    g.addConnection(0, 1);
    g.addConnection(0, 2);
    g.addConnection(1, 3);
    g.addConnection(2, 3);

    g.display();

    return 0;
}
