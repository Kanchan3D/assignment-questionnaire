// Question 12: Undo Feature in Text Editor
// Language: C++

#include <iostream>
#include <string>
using namespace std;

class TextEditor {
private:
    static const int MAX_SIZE = 100000;
    string stack[MAX_SIZE];  // Array based stack
    int top;                 // Top of stack
    string currentText;      // Current text content

public:
    TextEditor() : top(-1), currentText("") {}

    // Check if stack is full
    bool isFull() const {
        return top >= MAX_SIZE - 1;
    }

    // Check if stack is empty
    bool isEmpty() const {
        return top < 0;
    }

    // Push word to stack and add to text
    void typeWord(const string& word) {
        if(isFull()) {
            cout << "Error: Cannot type more words, buffer full" << endl;
            return;
        }

        if(word.length() > 50) {
            cout << "Error: Word too long (max 50 characters)" << endl;
            return;
        }

        // Add word to stack
        stack[++top] = word;
        
        // Update current text
        if(!currentText.empty()) {
            currentText += " ";
        }
        currentText += word;

        // Display current state
        cout << "Typed: " << word << endl;
        cout << "Current text: " << currentText << endl;
    }

    // Pop word from stack (undo)
    bool undo() {
        if(isEmpty()) {
            cout << "Nothing to undo" << endl;
            return false;
        }

        // Remove last word from text
        string lastWord = stack[top--];
        int pos = currentText.rfind(lastWord);
        if(pos != string::npos) {
            if(pos == 0) {
                currentText = currentText.substr(lastWord.length());
            } else {
                currentText = currentText.substr(0, pos - 1) + 
                            currentText.substr(pos + lastWord.length());
            }
        }

        // Trim any extra spaces
        while(!currentText.empty() && currentText[0] == ' ') {
            currentText = currentText.substr(1);
        }
        while(!currentText.empty() && currentText[currentText.length()-1] == ' ') {
            currentText = currentText.substr(0, currentText.length()-1);
        }

        cout << "Undo: removed '" << lastWord << "'" << endl;
        cout << "Current text: " << currentText << endl;
        return true;
    }

    // Display current stack content
    void displayStack() {
        cout << "\nWord History (from newest to oldest):" << endl;
        cout << "------------------------------------" << endl;
        
        if(isEmpty()) {
            cout << "No words in history" << endl;
            return;
        }

        for(int i = top; i >= 0; i--) {
            cout << stack[i];
            if(i > 0) cout << " -> ";
        }
        cout << endl;
    }
};

int main() {
    TextEditor editor;
    char choice;
    string word;

    do {
        cout << "\nText Editor Menu:" << endl;
        cout << "1. Type a word" << endl;
        cout << "2. Undo" << endl;
        cout << "3. Display word history" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();  // Clear input buffer

        switch(choice) {
            case '1':
                cout << "Enter word: ";
                getline(cin, word);
                editor.typeWord(word);
                break;

            case '2':
                editor.undo();
                break;

            case '3':
                editor.displayStack();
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
1. Implemented array-based stack for word storage
2. Maintained current text string for easy display
3. Added proper word boundaries with spaces
4. Implemented efficient undo operation
5. Added input validation for word length
*/
