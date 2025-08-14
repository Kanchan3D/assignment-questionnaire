// Question 5: Username Validator
// Language: C++

#include <iostream>
using namespace std;

class UsernameValidator {
private:
    static bool isLetter(char c) {
        return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
    }

    static bool isDigit(char c) {
        return c >= '0' && c <= '9';
    }

    static bool isValidCharacter(char c) {
        return isLetter(c) || isDigit(c);
    }

public:
    bool validateUsername(const string& username) {
        // Check length constraint (5-20 characters)
        if(username.length() < 5 || username.length() > 20) {
            return false;
        }

        // Check if first character is a letter
        if(!isLetter(username[0])) {
            return false;
        }

        // Check each character is either letter or digit
        for(char c : username) {
            if(!isValidCharacter(c)) {
                return false;
            }
        }

        return true;
    }
};

int main() {
    string username;
    cout << "Enter username to validate: ";
    cin >> username;

    UsernameValidator validator;
    bool isValid = validator.validateUsername(username);

    cout << (isValid ? "Valid Username" : "Invalid Username") << endl;

    return 0;
}

/*
Approach explanation:
1. Created separate methods for character type checking
2. Implemented all validation rules without using regex
3. Used simple character-by-character validation
4. Added proper length validation (5-20 characters)
5. Organized code in a class for better structure
*/
