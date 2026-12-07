
class MyHashMap {

private:

    static const int SIZE = 1000;

    struct Node {

        int key;
        int value;
        Node* next;

        Node(int k, int v) {

            key = k;
            value = v;
            next = NULL;
        }
    };

    Node* table[SIZE];

    int hashFunction(int key) {
        return key % SIZE;
    }

public:

    MyHashMap() {

        for (int i = 0; i < SIZE; i++) {
            table[i] = NULL;
        }
    }

    // Insert or update key-value pair
    void put(int key, int value) {

        int index = hashFunction(key);

        Node* temp = table[index];

        // Check if key already exists
        while (temp != NULL) {

            if (temp->key == key) {

                temp->value = value;

                return;
            }

            temp = temp->next;
        }

        // Key does not exist: insert new node
        Node* newNode = new Node(key, value);

        newNode->next = table[index];

        table[index] = newNode;
    }

    // Get value using key
    int get(int key) {

        int index = hashFunction(key);

        Node* temp = table[index];

        while (temp != NULL) {

            if (temp->key == key) {
                return temp->value;
            }

            temp = temp->next;
        }

        return -1;
    }

    // Remove key-value pair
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

    // Free allocated memory
    ~MyHashMap() {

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
 * Your MyHashMap object will be instantiated and called as such:
 * MyHashMap* obj = new MyHashMap();
 * obj->put(key,value);
 * int param_2 = obj->get(key);
 * obj->remove(key);
 */
