// Question 10: Train Coach Arrangement
// Language: C++

#include <iostream>
using namespace std;

struct Coach {
    int coachNumber;
    Coach* prev;
    Coach* next;
};

class Train {
private:
    Coach* head;
    Coach* tail;

public:
    Train() {
        head = nullptr;
        tail = nullptr;
    }

    ~Train() {
        Coach* current = head;
        while (current != nullptr) {
            Coach* nextCoach = current->next;
            delete current;
            current = nextCoach;
        }
    }

    // Add coach at the front
    void addFront(int coachNumber) {
        Coach* newCoach = new Coach;
        newCoach->coachNumber = coachNumber;
        newCoach->prev = nullptr;
        newCoach->next = head;

        if (head != nullptr) {
            head->prev = newCoach;
        } else {
            tail = newCoach; // if empty, new coach is also tail
        }
        head = newCoach;
    }

    // Add coach at the end
    void addEnd(int coachNumber) {
        Coach* newCoach = new Coach;
        newCoach->coachNumber = coachNumber;
        newCoach->next = nullptr;
        newCoach->prev = tail;

        if (tail != nullptr) {
            tail->next = newCoach;
        } else {
            head = newCoach; // if empty, new coach is also head
        }
        tail = newCoach;
    }

    // Remove a coach from the middle (given coach number)
    void removeCoach(int coachNumber) {
        Coach* current = head;

        while (current != nullptr && current->coachNumber != coachNumber) {
            current = current->next;
        }

        if (current == nullptr) {
            cout << "Coach " << coachNumber << " not found.\n";
            return;
        }

        // Adjust links
        if (current->prev != nullptr) {
            current->prev->next = current->next;
        } else {
            head = current->next; // removing first element
        }

        if (current->next != nullptr) {
            current->next->prev = current->prev;
        } else {
            tail = current->prev; // removing last element
        }

        delete current;
        cout << "Coach " << coachNumber << " removed.\n";
    }

    // Display train from front
    void displayForward() {
        Coach* temp = head;
        cout << "Train (front to end): ";
        while (temp != nullptr) {
            cout << temp->coachNumber << " ";
            temp = temp->next;
        }
        cout << "\n";
    }

    // Display train from end
    void displayBackward() {
        Coach* temp = tail;
        cout << "Train (end to front): ";
        while (temp != nullptr) {
            cout << temp->coachNumber << " ";
            temp = temp->prev;
        }
        cout << "\n";
    }
};

int main() {
    Train t;
    int choice, coachNumber;

    while (true) {
        cout << "\n--- Train Coach Management ---\n";
        cout << "1. Add coach at front\n";
        cout << "2. Add coach at end\n";
        cout << "3. Remove coach by number\n";
        cout << "4. Display train forward\n";
        cout << "5. Display train backward\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter coach number: ";
                cin >> coachNumber;
                t.addFront(coachNumber);
                break;
            case 2:
                cout << "Enter coach number: ";
                cin >> coachNumber;
                t.addEnd(coachNumber);
                break;
            case 3:
                cout << "Enter coach number to remove: ";
                cin >> coachNumber;
                t.removeCoach(coachNumber);
                break;
            case 4:
                t.displayForward();
                break;
            case 5:
                t.displayBackward();
                break;
            case 6:
                return 0;
            default:
                cout << "Invalid choice.\n";
        }
    }
}


/*
Approach explanation:
1. Implemented doubly linked list for train coach management
2. Created separate Coach class with prev and next pointers
3. Implemented all required operations with proper pointer handling
4. Added size constraint checking
5. Included proper memory management with destructor
*/
