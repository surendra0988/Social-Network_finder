#include <iostream>
#include <vector>
#include <queue>
#include <string>
using namespace std;

class SocialNetwork {
private:
    vector<string> users;
    vector<vector<int>> adj;

public:

    void addUser() {
        string name;

        cout << "Enter user name: ";
        cin >> name;

        users.push_back(name);
        adj.push_back(vector<int>());

        cout << "User added successfully!\n";
    }

    void showUsers() {
        if (users.empty()) {
            cout << "No users available!\n";
            return;
        }

        cout << "\n--- Registered Users ---\n";

        for (int i = 0; i < users.size(); i++) {
            cout << i << ". " << users[i] << endl;
        }
    }

    void addFriendship() {
        if (users.size() < 2) {
            cout << "Add at least two users first!\n";
            return;
        }

        showUsers();

        int u, v;

        cout << "Enter first user ID: ";
        cin >> u;

        cout << "Enter second user ID: ";
        cin >> v;

        if (u < 0 || v < 0 ||
            u >= users.size() || v >= users.size() || u == v) {
            cout << "Invalid user IDs!\n";
            return;
        }

        for (int x : adj[u]) {
            if (x == v) {
                cout << "Friendship already exists!\n";
                return;
            }
        }

        adj[u].push_back(v);
        adj[v].push_back(u);

        cout << "Friendship created successfully!\n";
    }

    void showFriends() {
        if (users.empty()) {
            cout << "No users available!\n";
            return;
        }

        showUsers();

        int u;

        cout << "Enter user ID: ";
        cin >> u;

        if (u < 0 || u >= users.size()) {
            cout << "Invalid user ID!\n";
            return;
        }

        cout << "Friends of " << users[u] << ":\n";

        if (adj[u].empty()) {
            cout << "No friends found!\n";
            return;
        }

        for (int x : adj[u]) {
            cout << users[x] << endl;
        }
    }

    void BFS() {
        if (users.empty()) {
            cout << "No users available!\n";
            return;
        }

        showUsers();

        int start;

        cout << "Enter starting user ID: ";
        cin >> start;

        if (start < 0 || start >= users.size()) {
            cout << "Invalid user ID!\n";
            return;
        }

        vector<bool> visited(users.size(), false);
        queue<int> q;

        visited[start] = true;
        q.push(start);

        cout << "\nBFS Traversal: ";

        while (!q.empty()) {
            int current = q.front();
            q.pop();

            cout << users[current] << " ";

            for (int x : adj[current]) {
                if (!visited[x]) {
                    visited[x] = true;
                    q.push(x);
                }
            }
        }

        cout << endl;
    }

    void DFS() {
        if (users.empty()) {
            cout << "No users available!\n";
            return;
        }

        showUsers();

        int start;

        cout << "Enter starting user ID: ";
        cin >> start;

        if (start < 0 || start >= users.size()) {
            cout << "Invalid user ID!\n";
            return;
        }

        vector<bool> visited(users.size(), false);

        cout << "\nDFS Traversal: ";

        dfsHelper(start, visited);

        cout << endl;
    }

    void dfsHelper(int current, vector<bool>& visited) {
        visited[current] = true;

        cout << users[current] << " ";

        for (int x : adj[current]) {
            if (!visited[x]) {
                dfsHelper(x, visited);
            }
        }
    }

    void findConnection() {
        if (users.size() < 2) {
            cout << "Add at least two users first!\n";
            return;
        }

        showUsers();

        int start, destination;

        cout << "Enter starting user ID: ";
        cin >> start;

        cout << "Enter destination user ID: ";
        cin >> destination;

        if (start < 0 || destination < 0 ||
            start >= users.size() ||
            destination >= users.size()) {
            cout << "Invalid user IDs!\n";
            return;
        }

        vector<bool> visited(users.size(), false);
        vector<int> parent(users.size(), -1);

        queue<int> q;

        visited[start] = true;
        q.push(start);

        while (!q.empty()) {
            int current = q.front();
            q.pop();

            if (current == destination)
                break;

            for (int x : adj[current]) {
                if (!visited[x]) {
                    visited[x] = true;
                    parent[x] = current;
                    q.push(x);
                }
            }
        }

        if (!visited[destination]) {
            cout << "No connection found!\n";
            return;
        }

        vector<int> path;

        int current = destination;

        while (current != -1) {
            path.push_back(current);
            current = parent[current];
        }

        cout << "\nConnection Found!\n";
        cout << "Shortest Path: ";

        for (int i = path.size() - 1; i >= 0; i--) {
            cout << users[path[i]];

            if (i != 0)
                cout << " -> ";
        }

        cout << "\nTotal connections: "
             << path.size() - 1 << endl;
    }
};

int main() {

    SocialNetwork sn;
    int choice;

    do {
        cout << "\n========== VS SOCIAL NETWORK ==========\n";
        cout << "1. Add User\n";
        cout << "2. Show All Users\n";
        cout << "3. Add Friendship\n";
        cout << "4. Show Friends\n";
        cout << "5. BFS Traversal\n";
        cout << "6. DFS Traversal\n";
        cout << "7. Find Connection\n";
        cout << "0. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {

            case 1:
                sn.addUser();
                break;

            case 2:
                sn.showUsers();
                break;

            case 3:
                sn.addFriendship();
                break;

            case 4:
                sn.showFriends();
                break;

            case 5:
                sn.BFS();
                break;

            case 6:
                sn.DFS();
                break;

            case 7:
                sn.findConnection();
                break;

            case 0:
                cout << "Thank you for using Social Network!\n";
                break;

            default:
                cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 0);

    return 0;
}
