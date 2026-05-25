#include <iostream>
#include <fstream>
#include <vector>
#include <limits>

using namespace std;



class Student {

public:

    int id;
    string name;
    int age;
    string grade;
    float marks;
    int attendance;

    void input() {

        cout << "Enter Student ID: ";
        cin >> id;

        cin.ignore();

        cout << "Enter Student Name: ";
        getline(cin, name);

        cout << "Enter Age: ";
        cin >> age;

        cin.ignore();

        cout << "Enter Class Grade: ";
        getline(cin, grade);

        cout << "Enter Marks: ";
        cin >> marks;

        cout << "Enter Attendance Percentage: ";
        cin >> attendance;
    }

    void display() {

        cout << "\nStudent ID: " << id;
        cout << "\nName: " << name;
        cout << "\nAge: " << age;
        cout << "\nClass Grade: " << grade;
        cout << "\nMarks: " << marks;
        cout << "\nAttendance: " << attendance << "%";
    }
};

class Teacher {

public:

    int id;
    string name;
    string subject;

    void input() {

        cout << "Enter Teacher ID: ";
        cin >> id;

        cin.ignore();

        cout << "Enter Teacher Name: ";
        getline(cin, name);

        cout << "Enter Subject: ";
        getline(cin, subject);
    }

    void display() {

        cout << "\nTeacher ID: " << id;
        cout << "\nTeacher Name: " << name;
        cout << "\nSubject: " << subject << endl;
    }
};

vector<Student> students;
vector<Teacher> teachers;

string calculateGrade(float marks) {

    if (marks >= 80)
        return "A";

    else if (marks >= 70)
        return "B";

    else if (marks >= 60)
        return "C";

    else if (marks >= 50)
        return "D";

    else
        return "F";
}

bool adminLogin() {

    string username;
    string password;

    cout << "\n===== ADMIN LOGIN =====\n";

    cout << "Username: ";
    cin >> username;

    cout << "Password: ";
    cin >> password;

    if (username == "admin" && password == "1234") {

        cout << "\nLogin Successful!\n";
        return true;
    }

    else {

        cout << "\nInvalid Username or Password!\n";
        return false;
    }
}

void saveStudents() {

    ofstream file("students.txt");

    for (Student s : students) {

        file << s.id << endl;
        file << s.name << endl;
        file << s.age << endl;
        file << s.grade << endl;
        file << s.marks << endl;
        file << s.attendance << endl;
    }

    file.close();
}

void loadStudents() {

    ifstream file("students.txt");

    Student s;

    while (file >> s.id) {

        file.ignore();

        getline(file, s.name);

        file >> s.age;
        file.ignore();

        getline(file, s.grade);

        file >> s.marks;
        file >> s.attendance;

        students.push_back(s);
    }

    file.close();
}

void saveTeachers() {

    ofstream file("teachers.txt");

    for (Teacher t : teachers) {

        file << t.id << endl;
        file << t.name << endl;
        file << t.subject << endl;
    }

    file.close();
}

void loadTeachers() {

    ifstream file("teachers.txt");

    Teacher t;

    while (file >> t.id) {

        file.ignore();

        getline(file, t.name);

        getline(file, t.subject);

        teachers.push_back(t);
    }

    file.close();
}
void addStudent() {

    Student s;

    s.input();

    students.push_back(s);

    saveStudents();

    cout << "\nStudent Added Successfully!\n";
}

void viewStudents() {

    if (students.empty()) {

        cout << "\nNo Students Found!\n";
        return;
    }

    for (Student s : students) {

        s.display();

        cout << "\nResult Grade: "
             << calculateGrade(s.marks);

        cout << "\n-----------------------\n";
    }
}

void searchStudent() {

    int id;

    cout << "Enter Student ID to Search: ";
    cin >> id;

    for (Student s : students) {

        if (s.id == id) {

            cout << "\nStudent Found!\n";

            s.display();

            cout << "\nResult Grade: "
                 << calculateGrade(s.marks);

            return;
        }
    }

    cout << "\nStudent Not Found!\n";
}

void deleteStudent() {

    int id;

    cout << "Enter Student ID to Delete: ";
    cin >> id;

    for (int i = 0; i < students.size(); i++) {

        if (students[i].id == id) {

            students.erase(students.begin() + i);

            saveStudents();

            cout << "\nStudent Deleted Successfully!\n";

            return;
        }
    }

    cout << "\nStudent Not Found!\n";
}

void updateStudent() {

    int id;

    cout << "Enter Student ID to Update: ";
    cin >> id;

    for (int i = 0; i < students.size(); i++) {

        if (students[i].id == id) {

            cout << "Student found. Enter new details:\n";

            saveStudents();

            cout << "Enter new name:\n";
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); //clear buffer
                                                        getline(cin, students[i].name);
                                                        cout << "Enter new age: ";
                                                        cin >> students[i].age;

                                                        cout << "Enter new grade:  ";
                                                        cin >> students[i].grade;

                                                        saveStudents();
                                                        cout << "\nStudent Updated Successfully!\n";

            return;
        }
    }

    cout << "\nStudent Not Found!\n";
}

void addTeacher() {

    Teacher t;

    t.input();

    teachers.push_back(t);

    saveTeachers();

    cout << "\nTeacher Added Successfully!\n";
}

void viewTeachers() {

    if (teachers.empty()) {

        cout << "\nNo Teachers Found!\n";
        return;
    }

    for (Teacher t : teachers) {

        t.display();

        cout << "\n-----------------------\n";
    }
}

int main() {

    loadStudents();
    loadTeachers();

    if (!adminLogin()) {
        return 0;
    }

    int choice;

    do {

        cout << "\n";
        cout << "===== SCHOOL MANAGEMENT SYSTEM =====\n";

        cout << "1. Add Student\n";
        cout << "2. View Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Add Teacher\n";
        cout << "7. View Teachers\n";
        cout << "8. Exit\n";

        cout << "Enter Your Choice: ";
        cin >> choice;

        switch (choice) {

        case 1:
            addStudent();
            break;

        case 2:
            viewStudents();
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
            addTeacher();
            break;

        case 7:
            viewTeachers();
            break;

        case 8:
            cout << "\nExiting Program...\n";
            break;

        default:
            cout << "\nInvalid Choice!\n";
        }

    } while (choice != 8);

    return 0;
}


