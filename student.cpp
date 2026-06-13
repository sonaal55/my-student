#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>

using namespace std;

class Student {
public:
    int id;
    char name[50];
    int age;
    char course[50];
    float marks;

    void input();
    void display();
};

void Student::input() {
    cout << "Enter Student ID: ";
    cin >> id;

    cin.ignore();

    cout << "Enter Name: ";
    cin.getline(name, 50);

    cout << "Enter Age: ";
    cin >> age;

    cin.ignore();

    cout << "Enter Course: ";
    cin.getline(course, 50);

    cout << "Enter Marks: ";
    cin >> marks;
}

void Student::display() {
    cout << left << setw(10) << id
         << setw(20) << name
         << setw(10) << age
         << setw(20) << course
         << setw(10) << marks << endl;
}

// Add Student
void addStudent() {
    Student s;

    ofstream file("students.dat", ios::binary | ios::app);

    s.input();

    file.write((char*)&s, sizeof(s));

    file.close();

    cout << "\nStudent Added Successfully!\n";
}

// Display Students
void displayStudents() {
    Student s;

    ifstream file("students.dat", ios::binary);

    cout << "\n================ STUDENT RECORDS ================\n";

    cout << left << setw(10) << "ID"
         << setw(20) << "Name"
         << setw(10) << "Age"
         << setw(20) << "Course"
         << setw(10) << "Marks" << endl;

    while (file.read((char*)&s, sizeof(s))) {
        s.display();
    }

    file.close();
}

// Search Student
void searchStudent() {
    Student s;
    int searchId;
    bool found = false;

    ifstream file("students.dat", ios::binary);

    cout << "Enter Student ID to Search: ";
    cin >> searchId;

    while (file.read((char*)&s, sizeof(s))) {
        if (s.id == searchId) {
            cout << "\nStudent Found:\n";

            cout << left << setw(10) << "ID"
                 << setw(20) << "Name"
                 << setw(10) << "Age"
                 << setw(20) << "Course"
                 << setw(10) << "Marks" << endl;

            s.display();

            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Student Not Found!\n";
    }

    file.close();
}

// Update Student
void updateStudent() {
    Student s;
    int updateId;
    bool found = false;

    fstream file("students.dat", ios::binary | ios::in | ios::out);

    cout << "Enter Student ID to Update: ";
    cin >> updateId;

    while (file.read((char*)&s, sizeof(s))) {
        if (s.id == updateId) {

            cout << "\nEnter New Details:\n";

            s.input();

            int position = file.tellg() - sizeof(s);

            file.seekp(position);

            file.write((char*)&s, sizeof(s));

            cout << "Student Record Updated Successfully!\n";

            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Student Not Found!\n";
    }

    file.close();
}

// Delete Student
void deleteStudent() {
    Student s;
    int deleteId;
    bool found = false;

    ifstream file("students.dat", ios::binary);
    ofstream temp("temp.dat", ios::binary);

    cout << "Enter Student ID to Delete: ";
    cin >> deleteId;

    while (file.read((char*)&s, sizeof(s))) {

        if (s.id == deleteId) {
            found = true;
            continue;
        }

        temp.write((char*)&s, sizeof(s));
    }

    file.close();
    temp.close();

    remove("students.dat");
    rename("temp.dat", "students.dat");

    if (found) {
        cout << "Student Deleted Successfully!\n";
    } else {
        cout << "Student Not Found!\n";
    }
}

int main() {

    int choice;

    do {

        cout << "\n=========== STUDENT MANAGEMENT SYSTEM ===========\n";

        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Exit\n";

        cout << "Enter Your Choice: ";
        cin >> choice;

        switch(choice) {

            case 1:
                addStudent();
                break;

            case 2:
                displayStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                updateStudent();
                break;

            case 5:
                deleteStudent();
                break;

            case 6:
                cout << "Exiting Program...\n";
                break;

            default:
                cout << "Invalid Choice!\n";
        }

    } while(choice != 6);

    return 0;
}