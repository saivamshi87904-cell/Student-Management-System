#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct Student {
    int rollNo;
    string name;
    int age;
};

void addStudent() {
    Student s;
    ofstream file("students.txt", ios::app);

    cout << "Enter Roll Number: ";
    cin >> s.rollNo;
    cin.ignore();

    cout << "Enter Name: ";
    getline(cin, s.name);

    cout << "Enter Age: ";
    cin >> s.age;

    file << s.rollNo << "," << s.name << "," << s.age << endl;
    file.close();

    cout << "Student Added Successfully!\n";
}

void displayStudents() {
    ifstream file("students.txt");
    string line;

    cout << "\n--- Student Records ---\n";
    while (getline(file, line)) {
        cout << line << endl;
    }
    file.close();
}

void updateStudent() {
    int roll;
    cout << "Enter Roll Number to Update: ";
    cin >> roll;

    ifstream file("students.txt");
    ofstream temp("temp.txt");

    Student s;
    bool found = false;

    while (file >> s.rollNo) {
        file.ignore();
        getline(file, s.name, ',');
        file >> s.age;
        file.ignore();

        if (s.rollNo == roll) {
            found = true;
            cout << "Enter New Name: ";
            cin.ignore();
            getline(cin, s.name);

            cout << "Enter New Age: ";
            cin >> s.age;
        }

        temp << s.rollNo << "," << s.name << "," << s.age << endl;
    }

    file.close();
    temp.close();

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if (found)
        cout << "Student Updated Successfully!\n";
    else
        cout << "Student Not Found!\n";
}

void deleteStudent() {
    int roll;
    cout << "Enter Roll Number to Delete: ";
    cin >> roll;

    ifstream file("students.txt");
    ofstream temp("temp.txt");

    Student s;
    bool found = false;

    while (file >> s.rollNo) {
        file.ignore();
        getline(file, s.name, ',');
        file >> s.age;
        file.ignore();

        if (s.rollNo == roll) {
            found = true;
            continue;
        }

        temp << s.rollNo << "," << s.name << "," << s.age << endl;
    }

    file.close();
    temp.close();

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if (found)
        cout << "Student Deleted Successfully!\n";
    else
        cout << "Student Not Found!\n";
}

int main() {
    int choice;

    do {
        cout << "\n===== Student Management System =====\n";
        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Update Student\n";
        cout << "4. Delete Student\n";
        cout << "5. Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: updateStudent(); break;
            case 4: deleteStudent(); break;
            case 5: cout << "Exiting...\n"; break;
            default: cout << "Invalid Choice!\n";
        }
    } while (choice != 5);

    return 0;
}
