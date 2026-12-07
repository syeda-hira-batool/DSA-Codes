
#include <iostream>
using namespace std;

enum State {
    EMPTY,
    OCCUPIED,
    DELETED
};

class OpenHashTable {

private:

    int* table;
    State* state;

    int size;
    int count;

    // 1. First Hash Function
    int hash1(int key) {
        return key % size;
    }

    // 2. Second Hash Function
    int hash2(int key) {
        return 7 - (key % 7);
    }

    // 3. Load Factor
    double loadFactor() {
        return (double)count / size;
    }

    // 4. Check Prime
    bool isPrime(int n) {

        if (n < 2)
            return false;

        for (int i = 2; i < n; i++) {
            if (n % i == 0)
                return false;
        }

        return true;
    }

    // 5. Find Next Prime
    int nextPrime(int n) {

        while (!isPrime(n)) {
            n++;
        }

        return n;
    }

    // 6. Insert Without Rehashing
    void insertWithoutRehash(int key) {

        for (int j = 0; j < size; j++) {

            int index = (hash1(key) +
                         j * hash2(key)) % size;

            if (state[index] != OCCUPIED) {

                table[index] = key;
                state[index] = OCCUPIED;
                count++;

                return;
            }
        }
    }

public:

    // 7. Constructor
    OpenHashTable(int s) {

        size = s;
        count = 0;

        table = new int[size];
        state = new State[size];

        for (int i = 0; i < size; i++) {
            table[i] = -1;
            state[i] = EMPTY;
        }
    }

    // 8. Rehash Function
    void rehash() {

        cout << "\nRehashing...\n";

        int oldSize = size;

        int* oldTable = table;
        State* oldState = state;

        // Increase size
        size = nextPrime(size * 2);

        // Create new arrays
        table = new int[size];
        state = new State[size];

        for (int i = 0; i < size; i++) {
            table[i] = -1;
            state[i] = EMPTY;
        }

        count = 0;

        // Reinsert old occupied elements
        for (int i = 0; i < oldSize; i++) {

            if (oldState[i] == OCCUPIED) {
                insertWithoutRehash(oldTable[i]);
            }
        }

        // Free old memory
        delete[] oldTable;
        delete[] oldState;

        cout << "New table size: " << size << endl;
        cout << "Rehash completed!\n";
    }

    // 9. Insert Function
    void insert(int key) {

        if (search(key) != -1) {
            cout << "Duplicate key!\n";
            return;
        }

        // Check load factor
        if ((double)(count + 1) / size >= 0.7) {
            rehash();
        }

        insertWithoutRehash(key);

        cout << key << " inserted.\n";

        cout << "Load Factor: "
             << loadFactor() << endl;
    }

    // 10. Search Function
    int search(int key) {

        for (int j = 0; j < size; j++) {

            int index = (hash1(key) +
                         j * hash2(key)) % size;

            if (state[index] == EMPTY) {
                return -1;
            }

            if (state[index] == OCCUPIED &&
                table[index] == key) {

                return index;
            }
        }

        return -1;
    }

    // 11. Delete Function
    void deleteKey(int key) {

        int index = search(key);

        if (index == -1) {
            cout << "Key not found!\n";
            return;
        }

        state[index] = DELETED;

        count--;

        cout << "Key deleted successfully.\n";
    }

    // 12. Display Function
    void display() {

        cout << "\nHash Table:\n";

        for (int i = 0; i < size; i++) {

            cout << i << " : ";

            if (state[i] == EMPTY) {
                cout << "EMPTY";
            }

            else if (state[i] == DELETED) {
                cout << "DELETED";
            }

            else {
                cout << table[i];
            }

            cout << endl;
        }

        cout << "\nTotal elements: " << count;
        cout << "\nTable size: " << size;
        cout << "\nLoad Factor: " << loadFactor() << endl;
    }

    // 13. Destructor
    ~OpenHashTable() {

        delete[] table;
        delete[] state;
    }
};


// MAIN FUNCTION
int main() {

    OpenHashTable ht(11);

    ht.insert(25);
    ht.insert(36);
    ht.insert(47);
    ht.insert(58);
    ht.insert(69);

    ht.display();

    cout << "\nSearching 47: ";

    int result = ht.search(47);

    if (result != -1)
        cout << "Found at index " << result;
    else
        cout << "Not found";

    cout << "\n\nDeleting 36...\n";

    ht.deleteKey(36);

    ht.display();

    return 0;
}

