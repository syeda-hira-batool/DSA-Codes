/*
Q3: Patients arrive at a hospital Emergency Room (ER). Each patient has a severity score. The hospital treats
one patient at a time, using the following rules:
The patient with the highest severity is treated first.
If two or more patients have the same severity, the one who arrives earlier is treated first.
You must implement the C++ function: void simulateER(int* severity, int n, int* treatmentOrder);
severity: an array of severity scores of the patients in arrival order
 n:  total number of patients
treatmentOrder:  an output array where you will store the order in which patients are treated. You
must store the patient indices (0 to n-1), where each index refers to the position of that patient in the
severity array.
You must simulate the ER using:
a Max-Heap to choose the patient with the highest severity
a Queue to break ties when severities are equal

*/


#include <iostream>
using namespace std;

const int MAX = 1000;

// Manually implemented Queue
class Queue {
public:
    int arr[MAX];
    int front;
    int rear;

    Queue() {
        front = 0;
        rear = -1;
    }

    bool isEmpty() {
        return front > rear;
    }

    void enqueue(int value) {
        if(rear == MAX - 1)
            return;

        arr[++rear] = value;
    }

    int dequeue() {
        if(isEmpty())
            return -1;

        return arr[front++];
    }
};


// Manually implemented Max Heap
class MaxHeap {
public:
    int heap[MAX];
    int size;

    MaxHeap() {
        size = 0;
    }

    void insert(int value) {

        int i = size;
        heap[size++] = value;

        // Heapify up
        while(i > 0) {

            int parent = (i - 1) / 2;

            if(heap[parent] < heap[i]) {

                swap(head[parent], heap[i])

                i = parent;
            }
            else {
                break;
            }
        }
    }

    int getMax() {
        return heap[0];
    }

    void heapifyDown(int i) {

        while(true) {

            int left = 2 * i + 1;
            int right = 2 * i + 2;

            int largest = i;

            if(left < size && heap[left] > heap[largest]) {
                largest = left;
            }

            if(right < size && heap[right] > heap[largest]) {
                largest = right;
            }

            if(largest != i) {

                swap(heap[i], heap[largest])

                i = largest;
            }
            else {
                break;
            }
        }
    }

    void removeMax() {

        if(size == 0)
            return;

        heap[0] = heap[size - 1];
        size--;

        if(size > 0)
            heapifyDown(0);
    }

    bool isEmpty() {
        return size == 0;
    }
};


// ER Simulation
void simulateER(int* severity, int n, int* treatmentOrder) {

    MaxHeap maxHeap;

    Queue queues[MAX];

    int uniqueSeverity[MAX];
    int count = 0;

    // STEP 1: Group patients by severity
    for(int i = 0; i < n; i++) {

        int position = -1;

        // Check if severity already exists
        for(int j = 0; j < count; j++) {

            if(uniqueSeverity[j] == severity[i]) {
                position = j;
                break;
            }
        }

        // New severity
        if(position == -1) {

            position = count;

            uniqueSeverity[count] = severity[i];
            count++;

            maxHeap.insert(severity[i]);
        }

        // Add patient index to corresponding queue
        queues[position].enqueue(i);
    }


    // STEP 2: Treat patients
    int k = 0;

    while(!maxHeap.isEmpty()) {

        int highest = maxHeap.getMax();

        maxHeap.removeMax();

        // Find corresponding queue
        for(int j = 0; j < count; j++) {

            if(uniqueSeverity[j] == highest) {

                while(!queues[j].isEmpty()) {

                    treatmentOrder[k] = queues[j].dequeue();
                    k++;
                }

                break;
            }
        }
    }
}


