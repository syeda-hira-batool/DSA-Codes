
#include <iostream>
using namespace std;

class OpenHashTable {

private:

    int* table;
    int size;
    int count;

    // 1. Hash Function
    int hashFunction(int key) {
        return key % size;
    }

    // 2. Calculate Load Factor
    double loadFactor() {
        return (double)count / size;
    }

    // 3. Find next prime number
    bool isPrime(int n) {

        if (n < 2)
            return false;

        for (int i = 2; i < n; i++) {
            if (n % i == 0)
                return false;
        }

        return true;
    }

    int nextPrime(int n) {

        while (!isPrime(n)) {
            n++;
        }

        return n;
    }

    // 4. Insert without checking load factor
    void insertWithoutRehash(int key) {

        int index = hashFunction(key);

        while (table[index] != -1) {
            index = (index + 1) % size;
        }

        table[index] = key;
        count++;
    }

public:

    // 5. Constructor
    OpenHashTable(int s) {

        size = s;
        count = 0;

        table = new int[size];

        for (int i = 0; i < size; i++) {
            table[i] = -1;
        }
    }

    // 6. Rehash Function
    void rehash() {

        cout << "\nRehashing started!\n";

        int oldSize = size;
        int* oldTable = table;

        // Double the size and find next prime
        size = nextPrime(size * 2);

        // Create new table
        table = new int[size];

        for (int i = 0; i < size; i++) {
            table[i] = -1;
        }

        // Reset count
        count = 0;

        // Reinsert all old elements
        for (int i = 0; i < oldSize; i++) {

            if (oldTable[i] != -1) {
                insertWithoutRehash(oldTable[i]);
            }
        }

        // Delete old table
        delete[] oldTable;

        cout << "New table size: " << size << endl;
        cout << "Rehashing completed!\n";
    }

    // 7. Insert Function
    void insert(int key) {

        // Check duplicate
        if (search(key) != -1) {
            cout << "Duplicate key!\n";
            return;
        }

        // Check load factor before insertion
        if ((double)(count + 1) / size >= 0.7) {
            rehash();
        }

        insertWithoutRehash(key);

        cout << key << " inserted successfully.\n";

        cout << "Load Factor: " << loadFactor() << endl;
    }

    // 8. Search Function
    int search(int key) {

        int index = hashFunction(key);
        int start = index;

        while (table[index] != -1) {

            if (table[index] == key) {
                return index;
            }

            index = (index + 1) % size;

            if (index == start) {
                break;
            }
        }

        return -1;
    }

    // 9. Display Function
    void display() {

        cout << "\nHash Table:\n";

        for (int i = 0; i < size; i++) {

            cout << i << " : ";

            if (table[i] == -1)
                cout << "EMPTY";
            else
                cout << table[i];

            cout << endl;
        }

        cout << "\nTotal elements: " << count;
        cout << "\nTable size: " << size;
        cout << "\nLoad Factor: " << loadFactor() << endl;
    }

    // 10. Destructor
    ~OpenHashTable() {
        delete[] table;
    }
};


int main() {

    OpenHashTable ht(7);

    int keys[] = {50, 700, 76, 85, 92, 73};

    for (int i = 0; i < 6; i++) {
        ht.insert(keys[i]);
    }

    ht.display();

    return 0;
}

