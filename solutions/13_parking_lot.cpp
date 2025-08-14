// Question 13: Circular Queue for Parking
// Language: C++

#include <iostream>
using namespace std;

class ParkingLot {
private:
    static const int MAX_SPOTS = 1000;
    int* spots;         // Array to store car numbers
    int front;          // Front of queue
    int rear;          // Rear of queue
    int size;          // Current number of cars
    int capacity;      // Total parking capacity

public:
    ParkingLot(int n = MAX_SPOTS) {
        capacity = (n <= MAX_SPOTS) ? n : MAX_SPOTS;
        spots = new int[capacity];
        front = rear = -1;
        size = 0;
    }

    ~ParkingLot() {
        delete[] spots;
    }

    // Check if parking lot is full
    bool isFull() const {
        return size == capacity;
    }

    // Check if parking lot is empty
    bool isEmpty() const {
        return size == 0;
    }

    // Add car to parking lot (enqueue)
    bool parkCar(int carNumber) {
        if(isFull()) {
            cout << "Sorry, parking lot is full" << endl;
            return false;
        }

        // If this is the first car
        if(isEmpty()) {
            front = rear = 0;
        } else {
            // Move rear to next position in circular manner
            rear = (rear + 1) % capacity;
        }

        spots[rear] = carNumber;
        size++;
        cout << "Car " << carNumber << " parked successfully" << endl;
        return true;
    }

    // Remove car from parking lot (dequeue)
    bool removeCar() {
        if(isEmpty()) {
            cout << "Parking lot is empty" << endl;
            return false;
        }

        int carNumber = spots[front];
        
        // If this is the last car
        if(front == rear) {
            front = rear = -1;
        } else {
            // Move front to next position in circular manner
            front = (front + 1) % capacity;
        }

        size--;
        cout << "Car " << carNumber << " left the parking lot" << endl;
        return true;
    }

    // Display all cars in parking order
    void displayParking() {
        if(isEmpty()) {
            cout << "Parking lot is empty" << endl;
            return;
        }

        cout << "\nCurrent Parking Status:" << endl;
        cout << "---------------------" << endl;
        
        int count = 0;
        int index = front;
        
        cout << "Entry -> ";
        while(count < size) {
            cout << "Car " << spots[index];
            if(count < size - 1) cout << " -> ";
            index = (index + 1) % capacity;
            count++;
        }
        cout << " -> Exit" << endl;

        cout << "\nTotal cars: " << size << "/" << capacity << endl;
    }
};

int main() {
    int capacity;
    cout << "Enter parking lot capacity (max 1000): ";
    cin >> capacity;

    if(capacity < 1 || capacity > 1000) {
        cout << "Invalid capacity" << endl;
        return 1;
    }

    ParkingLot parking(capacity);
    char choice;
    int carNumber;

    do {
        cout << "\nParking Lot Menu:" << endl;
        cout << "1. Park a car" << endl;
        cout << "2. Remove a car" << endl;
        cout << "3. Display parking status" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch(choice) {
            case '1':
                cout << "Enter car number: ";
                cin >> carNumber;
                parking.parkCar(carNumber);
                break;

            case '2':
                parking.removeCar();
                break;

            case '3':
                parking.displayParking();
                break;

            case '4':
                cout << "Exiting..." << endl;
                break;

            default:
                cout << "Invalid choice" << endl;
        }
    } while(choice != '4');

    return 0;
}

/*
Approach explanation:
1. Implemented circular queue using array for parking lot
2. Used modulo arithmetic for circular behavior
3. Maintained size variable for efficient full/empty checks
4. Added proper memory management with destructor
5. Included clear display of parking status
*/
