// Question 15: Priority-Based Job Scheduling (Heap)
// Language: C++

#include <iostream>
#include <string>
using namespace std;

struct Job {
    int id;
    int priority;
    string description;

    Job(int i = 0, int p = 0, string desc = "") 
        : id(i), priority(p), description(desc) {}
};

class JobScheduler {
private:
    static const int MAX_JOBS = 100000;
    Job* heap;
    int size;

    // Get parent index
    int parent(int i) { return (i - 1) / 2; }
    
    // Get left child index
    int leftChild(int i) { return 2 * i + 1; }
    
    // Get right child index
    int rightChild(int i) { return 2 * i + 2; }

    // Swap two jobs
    void swap(Job& a, Job& b) {
        Job temp = a;
        a = b;
        b = temp;
    }

    // Heapify subtree rooted at index i
    void heapifyDown(int i) {
        int largest = i;
        int left = leftChild(i);
        int right = rightChild(i);

        if(left < size && heap[left].priority > heap[largest].priority)
            largest = left;

        if(right < size && heap[right].priority > heap[largest].priority)
            largest = right;

        if(largest != i) {
            swap(heap[i], heap[largest]);
            heapifyDown(largest);
        }
    }

    // Maintain heap property after insertion
    void heapifyUp(int i) {
        while(i > 0 && heap[parent(i)].priority < heap[i].priority) {
            swap(heap[i], heap[parent(i)]);
            i = parent(i);
        }
    }

public:
    JobScheduler() : size(0) {
        heap = new Job[MAX_JOBS];
    }

    ~JobScheduler() {
        delete[] heap;
    }

    // Add new job to scheduler
    void addJob(int id, int priority, const string& description) {
        if(size >= MAX_JOBS) {
            cout << "Error: Job queue is full" << endl;
            return;
        }

        // Create new job and add to end of heap
        heap[size] = Job(id, priority, description);
        
        // Restore heap property
        heapifyUp(size);
        size++;

        cout << "Added job " << id << " with priority " << priority << endl;
    }

    // Get highest priority job
    bool getHighestPriorityJob(Job& job) {
        if(size == 0) {
            return false;
        }

        job = heap[0];

        // Replace root with last element
        heap[0] = heap[size - 1];
        size--;

        // Restore heap property
        heapifyDown(0);

        return true;
    }

    // Display all jobs in priority order
    void displayJobs() {
        if(size == 0) {
            cout << "No jobs in queue" << endl;
            return;
        }

        cout << "\nJob Queue (in priority order):" << endl;
        cout << "----------------------------" << endl;
        cout << "ID\tPriority\tDescription" << endl;
        
        // Create temporary array to store sorted jobs
        Job* temp = new Job[size];
        int tempSize = size;
        
        // Copy current heap
        for(int i = 0; i < size; i++) {
            temp[i] = heap[i];
        }
        
        // Extract all jobs in priority order
        while(tempSize > 0) {
            Job highestPriorityJob = temp[0];
            cout << highestPriorityJob.id << "\t" 
                 << highestPriorityJob.priority << "\t\t" 
                 << highestPriorityJob.description << endl;

            // Replace root with last element
            temp[0] = temp[tempSize - 1];
            tempSize--;

            // Restore heap property in temporary array
            int i = 0;
            while(true) {
                int largest = i;
                int left = 2 * i + 1;
                int right = 2 * i + 2;

                if(left < tempSize && temp[left].priority > temp[largest].priority)
                    largest = left;

                if(right < tempSize && temp[right].priority > temp[largest].priority)
                    largest = right;

                if(largest == i)
                    break;

                swap(temp[i], temp[largest]);
                i = largest;
            }
        }

        delete[] temp;
    }
};

int main() {
    JobScheduler scheduler;
    char choice;
    int id, priority;
    string description;

    do {
        cout << "\nJob Scheduler Menu:" << endl;
        cout << "1. Add job" << endl;
        cout << "2. Get highest priority job" << endl;
        cout << "3. Display all jobs" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();  // Clear input buffer

        switch(choice) {
            case '1':
                cout << "Enter job ID: ";
                cin >> id;
                cout << "Enter priority (higher number = higher priority): ";
                cin >> priority;
                cin.ignore();
                cout << "Enter job description: ";
                getline(cin, description);
                scheduler.addJob(id, priority, description);
                break;

            case '2': {
                Job highestJob;
                if(scheduler.getHighestPriorityJob(highestJob)) {
                    cout << "\nExecuting job:" << endl;
                    cout << "ID: " << highestJob.id << endl;
                    cout << "Priority: " << highestJob.priority << endl;
                    cout << "Description: " << highestJob.description << endl;
                } else {
                    cout << "No jobs in queue" << endl;
                }
                break;
            }

            case '3':
                scheduler.displayJobs();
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
1. Implemented max heap using array representation
2. Created Job structure to store job details
3. Used recursive heapify operations for maintaining heap property
4. Added proper memory management with constructor/destructor
5. Included display function that shows jobs in priority order
*/
