#include <iostream>
using namespace std;

void showMenu() {
    cout << "===== Student DB =====" << endl;
    cout << "1. Add student" << endl;
    cout << "2. Delete student" << endl;
    cout << "3. Update student" << endl;
    cout << "4. List students" << endl;
    cout << "0. Exit" << endl;
}

int main() {
    int choice;
    do {
        showMenu();
        cout << "Enter your choice: ";
        cin >> choice;
        switch (choice) {
            case 1:
                cout << "Add student - not implemented yet." << endl;
                break;
            case 2:
                cout << "Delete student - not implemented yet." << endl;
                break;
            case 3:
                cout << "Update student - not implemented yet." << endl;
                break;
            case 4:
                cout << "List students - not implemented yet." << endl;
                break;
            case 0:
                cout << "Exiting..." << endl;
                break;
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    } while (choice != 0);
    return 0;
}
