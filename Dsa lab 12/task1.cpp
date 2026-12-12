
#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Graph {
    vector<string> users;
    vector<vector<int>> adj;

public:
    Graph() {
        users = {"Ali", "Ahmed", "Sara", "Ayesha", "Usman"};
        adj.resize(5);
    }

    void addFriendship(int a, int b) {
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    void display() {
        for (int i = 0; i < 5; i++) {
            cout << users[i] << " : ";

            for (int j : adj[i]) {
                cout << users[j] << " ";
            }

            cout << endl;
        }
    }
};

int main() {
    Graph g;

    g.addFriendship(0, 1);
    g.addFriendship(0, 2);
    g.addFriendship(1, 3);
    g.addFriendship(2, 4);

    cout << "Friendship Network:\n";
    g.display();

    return 0;
}
