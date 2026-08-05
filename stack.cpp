#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main() {
    vector<string> bookStack;
    int choice;
    string bookName;

    while (true) {
        cout << "\n--- BOOK STACK MENU ---\n";
        cout << "1. Push (Add Book)\n";
        cout << "2. Pop (Remove Top Book)\n";
        cout << "3. Peek (View Top Book)\n";
        cout << "4. Display All Books\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        cin.ignore();

        switch (choice) {
            case 1:
                cout << "Enter the name of the book: ";
                getline(cin, bookName);
                bookStack.push_back(bookName);
                cout << "\"" << bookName << "\" added to the stack.\n";
                break;

            case 2:
                if (bookStack.empty()) {
                    cout << "Stack Underflow! No books to remove.\n";
                } else {
                    cout << "Removed top book: \"" << bookStack.back() << "\"\n";
                    bookStack.pop_back();
                }
                break;

            case 3:
                if (bookStack.empty()) {
                    cout << "Stack is empty.\n";
                } else {
                    cout << "Top book is: \"" << bookStack.back() << "\"\n";
                }
                break;

            case 4:
                if (bookStack.empty()) {
                    cout << "Stack is empty.\n";
                } else {
                    cout << "Books in stack (Top to Bottom):\n";
                    for (int i = bookStack.size() - 1; i >= 0; i--) {
                        cout << "- " << bookStack[i] << "\n";
                    }
                }
                break;

            case 5:
                cout << "Exiting program. Goodbye!\n";
                return 0;

            default:
                cout << "Invalid choice! Please try again.\n";
        }
    }

    return 0;
}