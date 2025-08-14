// Question 1: Sales Report Analysis
// Language: C++

#include <iostream>
using namespace std;

class SalesAnalyzer {
private:
    static const int MAX_DAYS = 31;
    int sales[MAX_DAYS];
    int numDays;

public:
    SalesAnalyzer(int n) {
        numDays = (n <= MAX_DAYS && n >= 1) ? n : MAX_DAYS;
    }

    void inputSales() {
        cout << "Enter sales for " << numDays << " days:\n";
        for(int i = 0; i < numDays; i++) {
            cout << "Day " << (i + 1) << ": ";
            cin >> sales[i];
        }
    }
    void analyzeSales() {
        int maxSales = sales[0];
        int minSales = sales[0];
        int maxDay = 1;
        int minDay = 1;
        long long totalSales = 0;  // Using long long to handle large sums
        // Find max, min and total using single loop
        for(int i = 0; i < numDays; i++) {
            if(sales[i] > maxSales) {
                maxSales = sales[i];
                maxDay = i + 1;
            }
            if(sales[i] < minSales) {
                minSales = sales[i];
                minDay = i + 1;
            }
            totalSales += sales[i];
        }
        // Calculate average
        double avgSales = static_cast<double>(totalSales) / numDays;
        // Display results
        cout << "\nSales Analysis Report:" << endl;
        cout << "Maximum sales: " << maxSales << " (Day " << maxDay << ")" << endl;
        cout << "Minimum sales: " << minSales << " (Day " << minDay << ")" << endl;
        cout << "Average sales: " << avgSales << endl;
    }
};

int main() {
    int n;
    cout << "Enter number of days (1-31): ";
    cin >> n;

    SalesAnalyzer analyzer(n);
    analyzer.inputSales();
    analyzer.analyzeSales();

    return 0;
}

/*
Approach explanation:
1. Created a class SalesAnalyzer to encapsulate the logic and data
2. Used a single array to store sales data with size constraint of 31
3. Implemented a single loop solution to find max, min, and calculate average
4. Used proper data types (long long for total) to handle large numbers
5. Added input validation for number of days
*/
