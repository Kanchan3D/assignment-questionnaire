// Question 7: Minimum Window Substring Finder
// Language: C++

#include <iostream>
#include <string>
using namespace std;

class MinWindowFinder {
private:
    static const int CHAR_COUNT = 256;  // Using full ASCII range for characters

    // Convert character to lowercase
    char toLowerCase(char c) {
        if(c >= 'A' && c <= 'Z') {
            return c - 'A' + 'a';
        }
        return c;
    }

    // Check if window contains all required characters
    bool hasAllChars(int windowCount[], int targetCount[]) {
        for(int i = 0; i < CHAR_COUNT; i++) {
            if(windowCount[i] < targetCount[i]) {
                return false;
            }
        }
        return true;
    }

public:
    string findMinWindow(string text, string pattern) {
        // Convert strings to lowercase for case-insensitive comparison
        for(char& c : text) c = toLowerCase(c);
        for(char& c : pattern) c = toLowerCase(c);

        // Count required characters
        int targetCount[CHAR_COUNT] = {0};
        for(char c : pattern) {
            targetCount[c]++;
        }

        // Initialize sliding window variables
        int windowCount[CHAR_COUNT] = {0};
        int start = 0, minStart = -1;
        int minLength = text.length() + 1;
        
        // Process each character of text
        for(int end = 0; end < text.length(); end++) {
            // Add current character to window
            windowCount[text[end]]++;
            
            // Try to minimize window from start
            while(hasAllChars(windowCount, targetCount)) {
                // Update minimum window if current is smaller
                if(end - start + 1 < minLength) {
                    minLength = end - start + 1;
                    minStart = start;
                }
                
                // Remove starting character and move window
                windowCount[text[start]]--;
                start++;
            }
        }

        // Return result
        if(minStart == -1) {
            return "No valid window found";
        }
        return text.substr(minStart, minLength);
    }
};

int main() {
    string text, pattern;
    
    cout << "Enter the text (max 100000 characters): ";
    getline(cin, text);
    
    cout << "Enter the pattern to search (max 52 characters): ";
    getline(cin, pattern);

    // Input validation
    if(text.length() > 100000 || pattern.length() > 52) {
        cout << "Error: Input size exceeds constraints" << endl;
        return 1;
    }

    MinWindowFinder finder;
    string result = finder.findMinWindow(text, pattern);
    cout << "Result: " << result << endl;

    return 0;
}

/*
Approach explanation:
1. Used sliding window technique to achieve O(n) time complexity
2. Implemented case-insensitive comparison by converting to lowercase
3. Used frequency arrays instead of maps for character counting
4. Optimized window minimization by shrinking from start
5. Added proper input validation for constraints
*/
