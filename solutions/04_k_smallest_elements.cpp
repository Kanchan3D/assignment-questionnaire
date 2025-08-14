// Question 4: Find K Smallest Elements (Heap)
// Language: C++

#include <iostream>
using namespace std;

class MinHeap {
private:
    static const int MAX_SIZE = 100000;
    int heap[MAX_SIZE];
    int size;

    void heapifyUp(int index) {
        if(index == 0) return;
        int parent = (index - 1) / 2;
        if(heap[parent] > heap[index]) {
            swap(heap[parent], heap[index]);
            heapifyUp(parent);
        }
    }

    void heapifyDown(int index) {
        int smallest = index;
        int left = 2 * index + 1;
        int right = 2 * index + 2;

        if(left < size && heap[left] < heap[smallest])
            smallest = left;

        if(right < size && heap[right] < heap[smallest])
            smallest = right;

        if(smallest != index) {
            swap(heap[index], heap[smallest]);
            heapifyDown(smallest);
        }
    }

    void swap(int& a, int& b) {
        int temp = a;
        a = b;
        b = temp;
    }

public:
    MinHeap() : size(0) {}

    void insert(int value) {
        if(size >= MAX_SIZE) return;
        
        heap[size] = value;
        heapifyUp(size);
        size++;
    }

    int extractMin() {
        if(size == 0) return -1;

        int min = heap[0];
        heap[0] = heap[size - 1];
        size--;
        heapifyDown(0);
        return min;
    }

    int getSize() const {
        return size;
    }
};

class KSmallestFinder {
private:
    MinHeap heap;

public:
    void findKSmallest(int prices[], int n, int k) {
        // Build min heap with all elements
        for(int i = 0; i < n; i++) {
            heap.insert(prices[i]);
        }

        // Extract k smallest elements
        cout << "\nThe " << k << " cheapest items are:" << endl;
        for(int i = 0; i < k && heap.getSize() > 0; i++) {
            cout << heap.extractMin() << " ";
        }
        cout << endl;
    }
};

int main() {
    int n, k;
    cout << "Enter number of items (1-100000): ";
    cin >> n;
    cout << "Enter k (number of cheapest items to find): ";
    cin >> k;

    if(k > n) {
        cout << "Error: k cannot be greater than n" << endl;
        return 1;
    }

    int* prices = new int[n];
    cout << "Enter " << n << " item prices:" << endl;
    for(int i = 0; i < n; i++) {
        cout << "Item " << (i + 1) << ": ";
        cin >> prices[i];
    }

    KSmallestFinder finder;
    finder.findKSmallest(prices, n, k);

    delete[] prices;
    return 0;
}

/*
Approach explanation:
1. Implemented MinHeap class with all necessary operations
2. Used array-based heap implementation for efficiency
3. Implemented heapifyUp and heapifyDown for maintaining heap property
4. Created separate class for finding k smallest elements
5. Achieved O(n log n) time complexity as required
*/
