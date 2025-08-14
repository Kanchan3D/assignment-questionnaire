// Question 8: Longest Repeating Character Replacement
// Language: C++

#include <iostream>
#include <string>
using namespace std;

class CharacterReplacer {
private:
    static const int ALPHABET_SIZE = 26;  // Only uppercase letters A-Z

    // Get maximum frequency in current window
    int getMaxFrequency(int freq[]) {
        int maxFreq = 0;
        for(int i = 0; i < ALPHABET_SIZE; i++) {
            maxFreq = max(maxFreq, freq[i]);
        }
        return maxFreq;
    }

    // Validate string contains only uppercase letters
    bool isValidString(const string& str) {
        for(char c : str) {
            if(c < 'A' || c > 'Z') {
                return false;
            }
        }
        return true;
    }

public:
    int findLongestReplacement(const string& str, int k) {
        if(!isValidString(str)) {
            cout << "Error: String must contain only uppercase letters A-Z" << endl;
            return -1;
        }

        int freq[ALPHABET_SIZE] = {0};  // Frequency count of each character
        int maxLen = 0;  // Maximum valid substring length
        int start = 0;   // Window start

        // Process each character using sliding window
        for(int end = 0; end < str.length(); end++) {
            freq[str[end] - 'A']++;  // Add current character to frequency count

            // Current window size
            int windowSize = end - start + 1;

            // Maximum frequency of any character in current window
            int maxFreq = getMaxFrequency(freq);

            // If window is invalid (needs more than k replacements)
            while(windowSize - maxFreq > k) {
                freq[str[start] - 'A']--;  // Remove starting character
                start++;
                windowSize--;
                maxFreq = getMaxFrequency(freq);
            }

            // Update maximum length if current window is valid
            maxLen = max(maxLen, windowSize);
        }

        return maxLen;
    }
};

int main() {
    string str;
    int k;

    cout << "Enter a string of uppercase letters (A-Z): ";
    cin >> str;

    cout << "Enter k (maximum characters to replace): ";
    cin >> k;

    // Input validation
    if(str.length() > 100000) {
        cout << "Error: String length exceeds maximum limit" << endl;
        return 1;
    }

    CharacterReplacer replacer;
    int result = replacer.findLongestReplacement(str, k);
    
    if(result != -1) {
        cout << "Length of longest valid substring: " << result << endl;
    }

    return 0;
}

/*
Approach explanation:
1. Used sliding window technique for O(n) time complexity
2. Maintained frequency count of characters in current window
3. Optimized by tracking maximum frequency in window
4. Added input validation for uppercase letters only
5. Implemented efficient window size adjustment
*/
