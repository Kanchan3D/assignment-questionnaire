// Question 2: Student Ranking
// Language: C++

#include <iostream>
using namespace std;

class StudentRanking {
private:
    static const int MAX_STUDENTS = 1000;
    int marks[MAX_STUDENTS];
    int numStudents;

    void selectionSort() {
        // Implementation of selection sort in descending order
        for(int i = 0; i < numStudents - 1; i++) {
            int maxIndex = i;
            
            // Find the maximum element in unsorted array
            for(int j = i + 1; j < numStudents; j++) {
                if(marks[j] > marks[maxIndex]) {
                    maxIndex = j;
                }
            }

            // Swap the found maximum element with the first element
            if(maxIndex != i) {
                int temp = marks[i];
                marks[i] = marks[maxIndex];
                marks[maxIndex] = temp;
            }
        }
    }

public:
    StudentRanking(int n) {
        numStudents = (n <= MAX_STUDENTS && n >= 1) ? n : MAX_STUDENTS;
    }

    void inputMarks() {
        cout << "Enter marks for " << numStudents << " students (0-100):\n";
        for(int i = 0; i < numStudents; i++) {
            do {
                cout << "Student " << (i + 1) << ": ";
                cin >> marks[i];
            } while(marks[i] < 0 || marks[i] > 100);  // Input validation
        }
    }

    void displayRanking() {
        // Sort marks in descending order
        selectionSort();

        // Display sorted marks with ranks
        cout << "\nStudent Rankings:" << endl;
        cout << "Rank\tMarks" << endl;
        for(int i = 0; i < numStudents; i++) {
            cout << (i + 1) << "\t" << marks[i] << endl;
        }
    }
};

int main() {
    int n;
    cout << "Enter number of students (1-1000): ";
    cin >> n;

    StudentRanking ranking(n);
    ranking.inputMarks();
    ranking.displayRanking();

    return 0;
}

/*
Approach explanation:
1. Created a class StudentRanking to organize the code
2. Implemented selection sort manually for descending order
3. Added input validation to ensure marks are between 0 and 100
4. Used proper array bounds checking
5. Included clear output formatting with ranks
*/
