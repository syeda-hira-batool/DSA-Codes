#include <iostream>
using namespace std;

const int MAX = 100;

int adj[MAX][MAX];
bool visited[MAX];

int stack[MAX];
int top = -1;

int vertices;

// Push into stack
void push(int value){
	
    stack[++top] = value;
}

// Pop from stack
int pop(){
	
    return stack[top--];
}

// Recursive DFS
void DFS(int vertex){
	
    visited[vertex] = true;

    for (int i = 0; i < vertices; i++){
    	
        if (adj[vertex][i] == 1 && !visited[i]){
            DFS(i);
        }
    }

    // Push AFTER visiting all adjacent vertices
    push(vertex);
}

// Topological Sort
void topologicalSort(){
	
    // Initially all vertices are unvisited
    for (int i = 0; i < vertices; i++){
        visited[i] = false;
    }

    // DFS for every unvisited vertex
    for (int i = 0; i < vertices; i++){
    	
        if (!visited[i]){
            DFS(i);
        }
    }

    cout << "\nTopological Sort: ";

    while (top != -1){
        cout << pop() << " ";
    }
}

int main(){
	
    cout << "Enter number of vertices: ";
    cin >> vertices;

    cout << "Enter adjacency matrix:\n";

    for (int i = 0; i < vertices; i++){
    	
        for (int j = 0; j < vertices; j++){
            cin >> adj[i][j];
        }
    }

    topologicalSort();

    return 0;
}
