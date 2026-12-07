
class MyHashSet {

private:

    static const int SIZE = 1000;

    struct Node {
        int key;
        Node* next;

        Node(int k) {
            key = k;
            next = NULL;
        }
    };

    Node* table[SIZE];

    int hashFunction(int key) {
        return key % SIZE;
    }

public:

    MyHashSet() {

        for (int i = 0; i < SIZE; i++) {
            table[i] = NULL;
        }
    }

    // Insert a key
    void add(int key) {

        int index = hashFunction(key);

        Node* temp = table[index];

        // Check duplicate
        while (temp != NULL) {

            if (temp->key == key) {
                return;
            }

            temp = temp->next;
        }

        // Insert at beginning
        Node* newNode = new Node(key);

        newNode->next = table[index];

        table[index] = newNode;
    }

    // Remove a key
    void remove(int key) {

        int index = hashFunction(key);

        Node* temp = table[index];
        Node* prev = NULL;

        while (temp != NULL) {

            if (temp->key == key) {

                if (prev == NULL) {
                    table[index] = temp->next;
                }

                else {
                    prev->next = temp->next;
                }

                delete temp;
                return;
            }

            prev = temp;
            temp = temp->next;
        }
    }

    // Search for a key
    bool contains(int key) {

        int index = hashFunction(key);

        Node* temp = table[index];

        while (temp != NULL) {

            if (temp->key == key) {
                return true;
            }

            temp = temp->next;
        }

        return false;
    }

    // Free allocated memory
    ~MyHashSet() {

        for (int i = 0; i < SIZE; i++) {

            Node* temp = table[i];

            while (temp != NULL) {

                Node* del = temp;

                temp = temp->next;

                delete del;
            }
        }
    }
};


/**
 * Your MyHashSet object will be instantiated and called as such:
 * MyHashSet* obj = new MyHashSet();
 * obj->add(key);
 * obj->remove(key);
 * bool param_3 = obj->contains(key);
 */
