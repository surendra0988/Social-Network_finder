
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#define MAX_USERS 100
#define NAME_SIZE 50
void displayAllUsers(void);
void addUser(void);
void addFriendship(void);
void displayFriends(void);
void BFS(void);
void DFS(void);
void mutualFriends(void);
void recommendFriends(void);
void networkStats(void);
void initializeGraph(void);
void freeGraph(void);
bool validUser(int id);
bool isConnected(int id1, int id2);
int countMutual(int id1, int id2);
void dfsTraversal(int id, bool visited[]);

typedef struct Node {
    int userId;
    struct Node* next;
} Node;
typedef struct User {
    int id;
    char name[NAME_SIZE];
} User;
Node* adj[MAX_USERS];
User users[MAX_USERS];
int userCount = 0;
void initializeGraph() {
    for (int i = 0; i < MAX_USERS; i++) {
        adj[i] = NULL;
    }
}

bool validUser(int id) {
    return id >= 1 && id <= userCount;
}

bool isConnected(int id1, int id2) {
    Node* temp = adj[id1 - 1];

    while (temp != NULL) {
        if (temp->userId == id2)
            return true;

        temp = temp->next;
    }

    return false;
}


void addUser() {
    if (userCount >= MAX_USERS) {
        printf("\nNetwork is full!\n");
        return;
    }

    char name[NAME_SIZE];

    printf("Enter user name: ");

    if (fgets(name, sizeof(name), stdin) == NULL)
        return;

    name[strcspn(name, "\n")] = '\0';

    if (strlen(name) == 0) {
        printf("\nName cannot be empty!\n");
        return;
    }

    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i].name, name) == 0) {
            printf("\nUser already exists!\n");
            return;
        }
    }

    users[userCount].id = userCount + 1;
    strcpy(users[userCount].name, name);

    printf("\nUser added successfully!\n");
    printf("User ID: %d\n", users[userCount].id);

    userCount++;
}


void addFriendship() {
    int id1, id2;

    displayAllUsers();

    printf("\nEnter first user ID: ");
    scanf("%d", &id1);

    printf("Enter second user ID: ");
    scanf("%d", &id2);

    if (!validUser(id1) || !validUser(id2)) {
        printf("\nInvalid user ID!\n");
        return;
    }

    if (id1 == id2) {
        printf("\nCannot connect a user with themselves!\n");
        return;
    }

    if (isConnected(id1, id2)) {
        printf("\nFriendship already exists!\n");
        return;
    }

    Node* node1 = malloc(sizeof(Node));
    Node* node2 = malloc(sizeof(Node));

    if (node1 == NULL || node2 == NULL) {
        free(node1);
        free(node2);
        printf("\nMemory allocation failed!\n");
        return;
    }

    node1->userId = id2;
    node1->next = adj[id1 - 1];

    node2->userId = id1;
    node2->next = adj[id2 - 1];

    adj[id1 - 1] = node1;
    adj[id2 - 1] = node2;

    printf("\nFriendship added successfully!\n");
}


void displayAllUsers() {
    if (userCount == 0) {
        printf("\nNo users registered!\n");
        return;
    }

    printf("\n========== ALL USERS ==========\n");

    for (int i = 0; i < userCount; i++) {
        printf("ID: %d | Name: %s\n",
               users[i].id,
               users[i].name);
    }
}


void displayFriends() {
    int id;

    printf("Enter user ID: ");
    scanf("%d", &id);

    if (!validUser(id)) {
        printf("\nInvalid user ID!\n");
        return;
    }

    printf("\nFriends of %s:\n", users[id - 1].name);

    Node* temp = adj[id - 1];

    if (temp == NULL) {
        printf("No friends found.\n");
        return;
    }

    while (temp != NULL) {
        printf("%s (ID: %d)\n",
               users[temp->userId - 1].name,
               temp->userId);

        temp = temp->next;
    }
}


void BFS() {
    int startId, endId;

    displayAllUsers();

    printf("\nEnter starting user ID: ");
    scanf("%d", &startId);

    printf("Enter destination user ID: ");
    scanf("%d", &endId);

    if (!validUser(startId) || !validUser(endId)) {
        printf("\nInvalid user ID!\n");
        return;
    }

    if (startId == endId) {
        printf("\nBoth users are the same.\n");
        return;
    }

    bool visited[MAX_USERS] = {false};
    int parent[MAX_USERS];
    int queue[MAX_USERS];

    for (int i = 0; i < MAX_USERS; i++)
        parent[i] = -1;

    int front = 0, rear = 0;

    queue[rear++] = startId;
    visited[startId - 1] = true;

    while (front < rear) {
        int current = queue[front++];

        if (current == endId)
            break;

        Node* temp = adj[current - 1];

        while (temp != NULL) {
            int next = temp->userId;

            if (!visited[next - 1]) {
                visited[next - 1] = true;
                parent[next - 1] = current;
                queue[rear++] = next;
            }

            temp = temp->next;
        }
    }

    if (!visited[endId - 1]) {
        printf("\nNo connection found!\n");
        return;
    }

    int path[MAX_USERS];
    int count = 0;
    int current = endId;

    while (current != -1) {
        path[count++] = current;

        if (current == startId)
            break;

        current = parent[current - 1];
    }

    printf("\n========== SHORTEST CONNECTION ==========\n");

    for (int i = count - 1; i >= 0; i--) {
        printf("%s", users[path[i] - 1].name);

        if (i > 0)
            printf(" -> ");
    }

    printf("\nConnection Distance: %d friendship(s)\n",
           count - 1);
}

void dfsTraversal(int id, bool visited[]) {
    visited[id - 1] = true;

    printf("%s -> ", users[id - 1].name);

    Node* temp = adj[id - 1];

    while (temp != NULL) {
        int next = temp->userId;

        if (!visited[next - 1]) {
            dfsTraversal(next, visited);
        }

        temp = temp->next;
    }
}

void DFS() {
    int id;

    displayAllUsers();

    printf("\nEnter starting user ID: ");
    scanf("%d", &id);

    if (!validUser(id)) {
        printf("\nInvalid user ID!\n");
        return;
    }

    bool visited[MAX_USERS] = {false};

    printf("\n========== DFS EXPLORATION ==========\n");

    dfsTraversal(id, visited);

    printf("END\n");
}

void mutualFriends() {
    int id1, id2, count = 0;

    displayAllUsers();

    printf("\nEnter first user ID: ");
    scanf("%d", &id1);

    printf("Enter second user ID: ");
    scanf("%d", &id2);

    if (!validUser(id1) || !validUser(id2) || id1 == id2) {
        printf("\nInvalid user IDs!\n");
        return;
    }

    printf("\n========== MUTUAL FRIENDS ==========\n");

    Node* temp = adj[id1 - 1];

    while (temp != NULL) {
        if (isConnected(id2, temp->userId)) {
            printf("%s\n", users[temp->userId - 1].name);
            count++;
        }

        temp = temp->next;
    }

    if (count == 0)
        printf("No mutual friends found.\n");
    else
        printf("Total Mutual Friends: %d\n", count);
}

int countMutual(int id1, int id2) {
    int count = 0;

    Node* temp = adj[id1 - 1];

    while (temp != NULL) {
        if (isConnected(id2, temp->userId))
            count++;

        temp = temp->next;
    }

    return count;
}

void recommendFriends() {
    int id;
    int score[MAX_USERS] = {0};
    int candidates[MAX_USERS];
    int count = 0;

    displayAllUsers();

    printf("\nEnter user ID: ");
    scanf("%d", &id);

    if (!validUser(id)) {
        printf("\nInvalid user ID!\n");
        return;
    }

    for (int i = 1; i <= userCount; i++) {
        if (i == id || isConnected(id, i))
            continue;

        score[i - 1] = countMutual(id, i);

        if (score[i - 1] > 0)
            candidates[count++] = i;
    }

    if (count == 0) {
        printf("\nNo recommendations available.\n");
        return;
    }

    // Selection Sort
    for (int i = 0; i < count - 1; i++) {
        int best = i;

        for (int j = i + 1; j < count; j++) {
            if (score[candidates[j] - 1] >
                score[candidates[best] - 1]) {
                best = j;
            }
        }

        int temp = candidates[i];
        candidates[i] = candidates[best];
        candidates[best] = temp;
    }

    printf("\n========== FRIEND RECOMMENDATIONS ==========\n");

    for (int i = 0; i < count; i++) {
        int candidate = candidates[i];

        printf("%d. %s | Mutual Friends: %d\n",
               i + 1,
               users[candidate - 1].name,
               score[candidate - 1]);
    }
}


void networkStats() {
    int totalEdges = 0;

    for (int i = 0; i < userCount; i++) {
        Node* temp = adj[i];

        while (temp != NULL) {
            totalEdges++;
            temp = temp->next;
        }
    }

    printf("\n========== NETWORK STATISTICS ==========\n");
    printf("Total Users       : %d\n", userCount);
    printf("Total Friendships : %d\n", totalEdges / 2);
    printf("Total Connections : %d\n", totalEdges);

    if (userCount > 0) {
        printf("Average Friends   : %.2f\n",
               (float)totalEdges / userCount);
    }
}


void freeGraph() {
    for (int i = 0; i < MAX_USERS; i++) {
        Node* temp = adj[i];

        while (temp != NULL) {
            Node* next = temp->next;
            free(temp);
            temp = next;
        }

        adj[i] = NULL;
    }
}



int main() {
    initializeGraph();

    int choice;

    printf("\n");
    printf("============================================\n");
    printf("       SOCIAL NETWORK CONNECTION FINDER\n");
    printf("============================================\n");

    while (1) {

        printf("\n");
        printf("=============== MAIN MENU =================\n");
        printf("1. Add New User\n");
        printf("2. Add Friendship\n");
        printf("3. Display All Users\n");
        printf("4. Display Friends\n");
        printf("5. Find Shortest Connection (BFS)\n");
        printf("6. Explore Network (DFS)\n");
        printf("7. Find Mutual Friends\n");
        printf("8. Friend Recommendations\n");
        printf("9. Network Statistics\n");
        printf("0. Exit\n");
        printf("============================================\n");

        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("\nInvalid input!\n");

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}

            continue;
        }

        switch (choice) {

            case 1:
                while (getchar() != '\n') {}
                addUser();
                break;

            case 2:
                addFriendship();
                break;

            case 3:
                displayAllUsers();
                break;

            case 4:
                displayFriends();
                break;

            case 5:
                BFS();
                break;

            case 6:
                DFS();
                break;

            case 7:
                mutualFriends();
                break;

            case 8:
                recommendFriends();
                break;

            case 9:
                networkStats();
                break;

            case 0:
                freeGraph();

                printf("\nThank you for using !\n");

                return 0;

            default:
                printf("\nInvalid choice\n");
        }
    }

    return 0;
}
