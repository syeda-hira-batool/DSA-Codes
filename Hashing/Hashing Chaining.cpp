#include <iostream>
using namespace std;

//chaining

const int SIZE = 10;

// Node of linked list
struct Node{
    int data;
    Node* next;
};

// Hash table (array of pointers)
Node* hashTable[SIZE];

// Initialize hash table
void initialize(){
	
    for (int i = 0; i < SIZE; i++){
        hashTable[i] = NULL;
    }
    
}

// Insert
void insert(int key){
	
    int index = key % SIZE;

    Node* newNode = new Node;
    newNode->data = key;
    newNode->next = hashTable[index];

    hashTable[index] = newNode;

    cout << key << " inserted at index " << index << endl;
}

// Search
void search(int key){
	
    int index = key % SIZE;

    Node* temp = hashTable[index];

    while (temp != NULL){
    	
        if (temp->data == key){
            cout << "Found: " << key << endl;
            return;
        }

        temp = temp->next;
    }

    cout << "Not found!" << endl;
}

// Display
void display(){
	
    for (int i = 0; i < SIZE; i++){
    	
        cout << i << " : ";

        Node* temp = hashTable[i];

        while (temp != NULL){
        	
            cout << temp->data << " -> ";
            temp = temp->next;
        }

        cout << "NULL" << endl;
    }
}


// Delete
void removeKey(int key){
	
    int index = key % SIZE;

    Node* temp = hashTable[index];
    Node* prev = NULL;

    while (temp != NULL){
    	
        if (temp->data == key){
        	
            if (prev == NULL){
            	hashTable[index] = temp->next;
			}
			
            else{
            	prev->next = temp->next;
			}

            delete temp;

            cout << "Deleted: " << key << endl;
            return;
        }

        prev = temp;
        temp = temp->next;
    }

    cout << "Key not found!" << endl;
}

int main(){

    initialize();

    insert(15);
    insert(25);
    insert(35);
    insert(12);
    insert(22);

    cout << "\nHash Table:\n";
    display();

    cout << "\nSearching:\n";
    search(25);

    cout << "\nDeleting:\n";
    removeKey(25);

    display();

    return 0;
}

