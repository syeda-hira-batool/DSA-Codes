#include <iostream>
using namespace std;

const int SIZE = 10;

int hashTable[SIZE];

int hashFunction(int key){
    return key % SIZE;
}

void insert(int key){
	
    int index = hashFunction(key);

    while (hashTable[index] != -1){
        index = (index + 1) % SIZE;
    }

    hashTable[index] = key;
}

void search(int key){
	
    int index = hashFunction(key);
    int start = index;

    while (hashTable[index] != -1){
    	
        if (hashTable[index] == key){
            cout << "Found at index: " << index << endl;
            return;
        }

        index = (index + 1) % SIZE;

        if (index == start){
        	break;
		}
    }

    cout << "Not found!" << endl;
}

void display(){
	
    for (int i = 0; i < SIZE; i++){
        cout << i << " : " << hashTable[i] << endl;
    }
}

void deleteKey(int key){
	
	int index = hashFunction(key);
	int start = index;
	
	while(hashTable[index] != -1){
		if(hashTable[index] == key){
			hashTable[index] = 0; //delete
			return;
		}
		index = (index+1) % SIZE;
		if(index == start){
			break;
		}
		return;
	}
	cout << "Key not found for deletion";
}

int main(){
	
    for (int i = 0; i < SIZE; i++){
    	hashTable[i] = -1;
	}

    insert(15);
    insert(25);
    insert(35);
    insert(12);

    display();

    search(25);

    return 0;
}

