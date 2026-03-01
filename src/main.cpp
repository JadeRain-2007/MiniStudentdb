#include <iostream>
#include <string>
#include "database.h"
using namespace std;

void showMenu() {
    cout << "===== Student DB =====" << endl;
    cout << "1. Add student" << endl;
    cout << "2. Delete student" << endl;
    cout << "3. Update student" << endl;
    cout << "4. List students" << endl;
    cout << "0. Exit" << endl;
}

void addStudent(Database& db) {
    string name;
    int age;
    double score;
    cout << "Enter name: ";
    cin >> name;
    cout << "Enter age: ";
    cin >> age;
    cout << "Enter score: ";
    cin >> score;

    string sql = "INSERT INTO student (name, age, score) VALUES ('"
                 + name + "', " + to_string(age) + ", " + to_string(score) + ");";
    if (db.execute(sql)) {
        cout << "Student added successfully." << endl;
    } else {
        cout << "Failed to add student." << endl;
    }
}

void deleteStudent(Database& db) {
    int id;
    cout << "Enter student ID to delete: ";
    cin >> id;
    string sql = "DELETE FROM student WHERE id = " + to_string(id) + ";";
    if (db.execute(sql)) {
        cout << "Student deleted (if existed)." << endl;
    } else {
        cout << "Delete failed." << endl;
    }
}

void updateStudent(Database& db) {
    int id;
    string name;
    int age;
    double score;
    cout << "Enter student ID to update: ";
    cin >> id;
    cout << "Enter new name: ";
    cin >> name;
    cout << "Enter new age: ";
    cin >> age;
    cout << "Enter new score: ";
    cin >> score;

    string sql = "UPDATE student SET name='" + name + "', age=" + to_string(age)
                 + ", score=" + to_string(score) + " WHERE id=" + to_string(id) + ";";
    if (db.execute(sql)) {
        cout << "Student updated successfully." << endl;
    } else {
        cout << "Update failed." << endl;
    }
}

void listStudents(Database& db) {
    string sql = "SELECT id, name, age, score FROM student;";
    sqlite3* conn = db.getConnection();
    if (!conn) {
        cerr << "Database not connected." << endl;
        return;
    }
    char* errMsg = nullptr;
    int rc = sqlite3_exec(conn, sql.c_str(), [](void* data, int argc, char** argv, char** colName) -> int {
        for (int i = 0; i < argc; i++) {
            cout << colName[i] << ": " << (argv[i] ? argv[i] : "NULL") << "\t";
        }
        cout << endl;
        return 0;
    }, nullptr, &errMsg);
    if (rc != SQLITE_OK) {
        cerr << "SQL error: " << errMsg << endl;
        sqlite3_free(errMsg);
    }
}

int main() {
    Database db("data/student.db");
    if (!db.getConnection()) {
        cerr << "Failed to open database. Exiting." << endl;
        return 1;
    }

    int choice;
    do {
        showMenu();
        cout << "Enter your choice: ";
        cin >> choice;
        switch (choice) {
            case 1:
                addStudent(db);
                break;
            case 2:
                deleteStudent(db);
                break;
            case 3:
                updateStudent(db);
                break;
            case 4:
                listStudents(db);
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
