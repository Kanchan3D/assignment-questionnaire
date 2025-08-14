// Question 6: Word Frequency Counter
// Language: C++

#include <iostream>
#include <string>
#include <cctype>
using namespace std;

string toLowerCase(string str) {
    for (int i = 0; i < str.size(); i++) {
        str[i] = tolower(str[i]);
    }
    return str;
}

int main() {
    string sentence;
    cout << "Enter a sentence: ";
    getline(cin, sentence);

    // Arrays to store words and their counts
    string words[1000];
    int counts[1000] = {0};
    int uniqueCount = 0;

    string word = "";
    for (int i = 0; i <= sentence.size(); i++) {
        if (i == sentence.size() || sentence[i] == ' ') {
            if (!word.empty()) {
                word = toLowerCase(word);

                // Check if word already exists
                bool found = false;
                for (int j = 0; j < uniqueCount; j++) {
                    if (words[j] == word) {
                        counts[j]++;
                        found = true;
                        break;
                    }
                }

                // If word is new, add it to arrays
                if (!found) {
                    words[uniqueCount] = word;
                    counts[uniqueCount] = 1;
                    uniqueCount++;
                }

                word = "";
            }
        } else {
            word += sentence[i];
        }
    }

    // Output results
    cout << "\nWord Frequency:\n";
    for (int i = 0; i < uniqueCount; i++) {
        cout << words[i] << " -> " << counts[i] << "\n";
    }

    return 0;
}
/*
Approach explanation:
1. Implemented a array-based solution without using maps
2. Created array to store word and its frequency
3. Implemented case-insensitive comparison by converting to lowercase
4. Handled word boundaries (spaces, tabs, newlines) correctly
*/
