// Question 3: Rotate an Array
// Language: C++

#include <iostream>
using namespace std;

class ArrayRotator {
private:
    static const int MAX_SIZE = 1000000;
    int arr[MAX_SIZE];
    int size;

    void reverseArray(int start, int end) {
        while(start < end) {
            int temp = arr[start];
            arr[start] = arr[end];
            arr[end] = temp;
            start++;
            end--;
        }
    }

public:
    ArrayRotator(int n) {
        size = (n <= MAX_SIZE && n >= 1) ? n : MAX_SIZE;
    }

    void inputArray() {
        cout << "Enter " << size << " player IDs:\n";
        for(int i = 0; i < size; i++) {
            cout << "Player " << (i + 1) << ": ";
            cin >> arr[i];
        }
    }

    void rotateArray(int k) {
        // Normalize k to be within array bounds
        k = k % size;
        if(k < 0) k += size;

        // Using reversal algorithm:
        // 1. Reverse first k elements
        // 2. Reverse remaining elements
        // 3. Reverse entire array
        
        reverseArray(0, k - 1);
        reverseArray(k, size - 1);
        reverseArray(0, size - 1);
    }

    void displayArray() {
        cout << "\nRotated array:" << endl;
        for(int i = 0; i < size; i++) {
            cout << arr[i] << " ";
        }
        cout << endl;
    }
};

int main() {
    int n, k;
    cout << "Enter size of array (1-1000000): ";
    cin >> n;
    cout << "Enter number of positions to rotate (0-" << n-1 << "): ";
    cin >> k;

    ArrayRotator rotator(n);
    rotator.inputArray();
    rotator.rotateArray(k);
    rotator.displayArray();

    return 0;
}

/*
Approach explanation:
1. Used reversal algorithm to achieve O(n) time complexity with O(1) extra space
2. Implemented array rotation using three reversals
3. Added input validation and bounds checking
4. Normalized rotation count k to handle large values
5. Encapsulated logic in a class for better organization
*/
