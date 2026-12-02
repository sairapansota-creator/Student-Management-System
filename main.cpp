
#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
#include <string>
#include <limits>
using namespace std;

class Student {
public:
    int rollNo;
    string name;
    float marks;

    char getGrade() const {
        if (marks >= 80) return 'A';
        if (marks >= 70) return 'B';
        if (marks >= 60) return 'C';
        if (marks >= 50) return 'D';
        return 'F';
    }
};

vector<Student> students;

// Save records permanently
void saveData() {
    ofstream file("students.txt");

    for (const auto& s : students) {
        file << s.rollNo << " "
             << quoted(s.name) << " "
             << s.marks << endl;
    }
}

// Load saved records
void loadData() {
    ifstream file("students.txt");
    Student s;

    while (file >> s.rollNo 
                >> quoted(s.name) 
                >> s.marks) {
        students.push_back(s);
    }
}

// Find student by roll number
int findStudent(int roll) {
    for (int i = 0; i < students.size(); i++) {
        if (students[i].rollNo == roll)
            return i;
    }
    return -1;
}

// Validate marks
float inputMarks() {
    float marks;

    while (true) {
        cout << "Enter marks (0-100): ";

        if (cin >> marks && marks >= 0 && marks <= 100)
            return marks;

        cout << "Invalid marks. Try again.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Add student
void addStudent() {
    Student s;

    cout << "\nEnter Roll Number: ";
    cin >> s.rollNo;

    if (findStudent(s.rollNo) != -1) {
        cout << "Roll number already exists!\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Student Name: ";
    getline(cin, s.name);

    s.marks = inputMarks();

    students.push_back(s);
    saveData();

    cout << "Student Added Successfully!\n";
}

// Display all students
void viewStudents() {
    if (students.empty()) {
        cout << "\nNo Records Found!\n";
        return;
    }

    cout << "\n========== STUDENT RECORDS ==========\n";

    cout << left
         << setw(12) << "Roll No"
         << setw(25) << "Name"
         << setw(12) << "Marks"
         << "Grade\n";

    cout << string(55, '-') << endl;

    for (const auto& s : students) {
        cout << left
             << setw(12) << s.rollNo
             << setw(25) << s.name
             << setw(12) << s.marks
             << s.getGrade() << endl;
    }
}

// Search student
void searchStudent() {
    int roll;

    cout << "Enter Roll Number: ";
    cin >> roll;

    int index = findStudent(roll);

    if (index == -1) {
        cout << "Student Not Found!\n";
        return;
    }

    Student s = students[index];

    cout << "\nRoll Number: " << s.rollNo;
    cout << "\nName: " << s.name;
    cout << "\nMarks: " << s.marks;
    cout << "\nGrade: " << s.getGrade() << endl;
}

// Update student
void updateStudent() {
    int roll;

    cout << "Enter Roll Number: ";
    cin >> roll;

    int index = findStudent(roll);

    if (index == -1) {
        cout << "Student Not Found!\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter New Name: ";
    getline(cin, students[index].name);

    students[index].marks = inputMarks();

    saveData();

    cout << "Record Updated Successfully!\n";
}

// Delete student
void deleteStudent() {
    int roll;

    cout << "Enter Roll Number: ";
    cin >> roll;

    int index = findStudent(roll);

    if (index == -1) {
        cout << "Student Not Found!\n";
        return;
    }

    students.erase(students.begin() + index);
    saveData();

    cout << "Record Deleted Successfully!\n";
}

// Main program
int main() {
    loadData();

    int choice;

    do {
        cout << "\n====================================\n";
        cout << "     STUDENT MANAGEMENT SYSTEM\n";
        cout << "====================================\n";
        cout << "1. Add Student\n";
        cout << "2. View All Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Exit\n";
        cout << "====================================\n";
        cout << "Enter Your Choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid Input!\n";
            continue;
        }

        switch (choice) {
            case 1: addStudent(); break;
            case 2: viewStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: cout << "Thank You!\n"; break;
            default: cout << "Invalid Choice!\n";
        }

    } while (choice != 6);

    return 0;
}