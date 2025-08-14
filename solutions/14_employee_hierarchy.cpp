// Question 14: Employee Hierarchy (Binary Tree)
// Language: C++

#include <iostream>
#include <string>
using namespace std;

class Employee {
public:
    string name;
    Employee* left;
    Employee* right;

    Employee(const string& empName) 
        : name(empName), left(nullptr), right(nullptr) {}
};

class EmployeeHierarchy {
private:
    Employee* root;
    int size;

    // Helper function for inorder traversal
    void inorderTraversal(Employee* node) {
        if(node != nullptr) {
            inorderTraversal(node->left);
            cout << node->name << endl;
            inorderTraversal(node->right);
        }
    }

    // Helper function to delete the tree
    void deleteTree(Employee* node) {
        if(node != nullptr) {
            deleteTree(node->left);
            deleteTree(node->right);
            delete node;
        }
    }

    // Helper function to insert employee
    Employee* insertRecursive(Employee* node, const string& name) {
        if(node == nullptr) {
            return new Employee(name);
        }

        // Insert into left subtree if name is lexicographically smaller
        if(name < node->name) {
            node->left = insertRecursive(node->left, name);
        }
        // Insert into right subtree if name is lexicographically larger
        else if(name > node->name) {
            node->right = insertRecursive(node->right, name);
        }
        // If name already exists, we'll ignore it
        return node;
    }

public:
    EmployeeHierarchy() : root(nullptr), size(0) {}

    ~EmployeeHierarchy() {
        deleteTree(root);
    }

    // Insert new employee
    void addEmployee(const string& name) {
        if(name.length() > 50) {
            cout << "Error: Name too long (max 50 characters)" << endl;
            return;
        }

        if(size >= 100000) {
            cout << "Error: Maximum employee limit reached" << endl;
            return;
        }

        root = insertRecursive(root, name);
        size++;
        cout << "Added employee: " << name << endl;
    }

    // Print hierarchy using inorder traversal
    void printHierarchy() {
        cout << "\nEmployee Hierarchy (Inorder Traversal):" << endl;
        cout << "------------------------------------" << endl;
        
        if(root == nullptr) {
            cout << "No employees in hierarchy" << endl;
            return;
        }

        inorderTraversal(root);
        cout << "\nTotal employees: " << size << endl;
    }
};

int main() {
    EmployeeHierarchy hierarchy;
    char choice;
    string name;

    do {
        cout << "\nEmployee Hierarchy Menu:" << endl;
        cout << "1. Add employee" << endl;
        cout << "2. Print hierarchy" << endl;
        cout << "3. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();  // Clear input buffer

        switch(choice) {
            case '1':
                cout << "Enter employee name: ";
                getline(cin, name);
                hierarchy.addEmployee(name);
                break;

            case '2':
                hierarchy.printHierarchy();
                break;

            case '3':
                cout << "Exiting..." << endl;
                break;

            default:
                cout << "Invalid choice" << endl;
        }
    } while(choice != '3');

    return 0;
}

/*
Approach explanation:
1. Implemented binary tree with Employee nodes
2. Used recursive approach for insertion and traversal
3. Maintained proper memory management with destructor
4. Added input validation for name length
5. Used inorder traversal for sorted output
*/
