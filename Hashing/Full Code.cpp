#include <iostream>
using namespace std;

const int EMPTY = 0, OCCUPIED = 1, DELETED = 2;

int *table;
int *states;
int tableSize;
int num = 0;
int mode = 1;

// 1. First Hash Function
int hashFunc1(int key) {
    return key % tableSize;
}

// 2. Second Hash Function
int hashFunc2(int key) {
    return 7 - (key % 7);
}

// 3. Collision Resolution
int hashFuncCall(int j, int k) {

    if (mode == 1) {
        // Linear Probing
        return (hashFunc1(k) + j) % tableSize;
    }
    else if (mode == 2) {
        // Quadratic Probing
        return (hashFunc1(k) + j * j) % tableSize;
    }
    else {
        // Double Hashing
        return (hashFunc1(k) + j * hashFunc2(k)) % tableSize;
    }
}

// 4. Initialize Hash Table
void init(int s) {

    tableSize = s;
    num = 0;

    table = new int[tableSize];
    states = new int[tableSize];

    for (int i = 0; i < tableSize; i++) {
        states[i] = EMPTY;
    }
}

// 5. Load Factor
double loadFactor() {
    return (double)num / tableSize;
}

// Forward Declaration
void rehash();

// 6. Insert
void insert(int key) {

    if (loadFactor() >= 0.7) {
        rehash();
    }

    for (int j = 0; j < tableSize; j++) {

        int index = hashFuncCall(j, key);

        if (states[index] != OCCUPIED) {

            table[index] = key;
            states[index] = OCCUPIED;

            num++;
            return;
        }
    }

    cout << "Cannot Insert the key" << endl;
}

// 7. Check Prime
bool isPrime(int n) {

    if (n < 2) {
        return false;
    }

    for (int i = 2; i * i <= n; i++) {

        if (n % i == 0) {
            return false;
        }
    }

    return true;
}

// 8. Find Next Prime
int nextPrime(int n) {

    while (!isPrime(n)) {
        n++;
    }

    return n;
}

// 9. Rehash
void rehash() {

    int oldSize = tableSize;

    int *oldTable = table;
    int *oldStates = states;

    // Find new prime table size
    int newSize = nextPrime(2 * oldSize);

    // Initialize new table
    tableSize = newSize;

    table = new int[tableSize];
    states = new int[tableSize];

    for (int i = 0; i < tableSize; i++) {
        states[i] = EMPTY;
    }

    num = 0;

    // Reinsert old occupied elements
    for (int i = 0; i < oldSize; i++) {

        if (oldStates[i] == OCCUPIED) {
            insert(oldTable[i]);
        }
    }

    // Delete old arrays
    delete[] oldTable;
    delete[] oldStates;
}

// 10. Display
void display() {

    cout << "\nHash Table:\n";

    for (int i = 0; i < tableSize; i++) {

        cout << i << " : ";

        if (states[i] == EMPTY) {
            cout << "EMPTY";
        }
        else if (states[i] == DELETED) {
            cout << "DELETED";
        }
        else {
            cout << table[i];
        }

        cout << endl;
    }

    cout << "Load Factor: " << loadFactor() << endl;
}

// 11. Main
int main() {

    int size, choice;

    cout << "Enter table size: ";
    cin >> size;

    size = nextPrime(size);

    init(size);

    cout << "\nChoose Collision Resolution:\n";
    cout << "1. Linear Probing\n";
    cout << "2. Quadratic Probing\n";
    cout << "3. Double Hashing\n";

    cin >> mode;

    if (mode < 1 || mode > 3) {
        cout << "Invalid mode!";
        delete[] table;
        delete[] states;
        return 0;
    }

    do {

        cout << "\n1. Insert";
        cout << "\n2. Display";
        cout << "\n3. Exit";

        cout << "\nEnter choice: ";
        cin >> choice;

        if (choice == 1) {

            int key;

            cout << "Enter key: ";
            cin >> key;

            insert(key);
        }
        else if (choice == 2) {
            display();
        }

    } while (choice != 3);

    delete[] table;
    delete[] states;

    return 0;
}

