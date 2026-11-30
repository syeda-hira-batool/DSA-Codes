#include <iostream>
using namespace std;

const int SIZE = 10;

int hashTable[SIZE];

void initialize(){
	
    for (int i = 0; i < SIZE; i++){
        hashTable[i] = -1;
    }
}

void insert(int key){
	
    int index = key % SIZE;

    for (int i = 0; i < SIZE; i++){
    	
        int newIndex = (index + i * i) % SIZE;

        if (hashTable[newIndex] == -1){
        	
            hashTable[newIndex] = key;
            cout << key << " inserted at " << newIndex << endl;
            return;
        }
    }

    cout << "Hash table is full or no slot found!" << endl;
}

void search(int key){
	
    int index = key % SIZE;

    for (int i = 0; i < SIZE; i++){
    	
        int newIndex = (index + i * i) % SIZE;

        if (hashTable[newIndex] == -1)
            break;

        if (hashTable[newIndex] == key){
            cout << "Found at index " << newIndex << endl;
            return;
        }
    }

    cout << "Not found!" << endl;
}

void deleteKey(int key){
	int index = key % SIZE;
	for(int i=0;i <SIZE; i++){
		int newIndex = (index + i*i) % SIZE;
		if(hashTable[newIndex] == -1){
			break;
		}
		if(hashTable[newIndex] == key){
			hashTable[newIndex] = -1;
			return;
		}
	}
	cout << "Key not found to delete" << endl;
	return;
}
void display(){
	
    for (int i = 0; i < SIZE; i++){
        cout << i << " : " << hashTable[i] << endl;
    }
}

int main(){
	
    initialize();

    insert(15);
    insert(25);
    insert(35);
    insert(45);

    display();

    search(35);

    return 0;
}

