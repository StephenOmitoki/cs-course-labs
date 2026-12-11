#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <algorithm>

using namespace std;

/* =======================
   STRUCT DEFINITIONS
   ======================= */

struct Student {
    int id;
    string lastName;
    string firstName;
    string phone;
    string email;
};

struct Course {
    string code;
    string semester;
    int id;
};

struct Grade {
    int studentId;
    string courseCode;
    string semester;
    double grade;
};

/* =======================
   GLOBAL DATA STORAGE
   ======================= */

vector<Student> students;
vector<Course> courses;
vector<Grade> grades;

/* =======================
   FILE LOADING FUNCTIONS
   ======================= */

void loadStudents() {
    students.clear();
    ifstream file("students.csv");
    string line;

    while (getline(file, line)) {
        if (line.empty()) continue; // skip empty lines
        stringstream ss(line);
        Student s;
        string temp;

        getline(ss, temp, ';'); s.id = stoi(temp);
        getline(ss, s.lastName, ';');
        getline(ss, s.firstName, ';');
        getline(ss, s.phone, ';');
        getline(ss, s.email, ';');

        students.push_back(s);
    }
}

void loadCourses() {
    courses.clear();
    ifstream file("courses.csv");
    string line;

    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        Course c;
        string temp;

        getline(ss, c.code, ';');
        getline(ss, c.semester, ';');
        getline(ss, temp, ';'); c.id = stoi(temp);

        courses.push_back(c);
    }
}

void loadGrades() {
    grades.clear();
    ifstream file("grades.csv");
    string line;

    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        Grade g;
        string temp;

        getline(ss, temp, ';'); g.studentId = stoi(temp);
        getline(ss, g.courseCode, ';');
        getline(ss, g.semester, ';');
        getline(ss, temp, ';'); g.grade = stod(temp);

        grades.push_back(g);
    }
}

/* =======================
   FILE SAVE FUNCTIONS
   ======================= */

void saveStudents() {
    ofstream file("students.csv");
    for (auto &s : students) {
        file << s.id << ";" << s.lastName << ";" << s.firstName << ";"
             << s.phone << ";" << s.email << endl;
    }
}

void saveCourses() {
    ofstream file("courses.csv");
    for (auto &c : courses) {
        file << c.code << ";" << c.semester << ";" << c.id << endl;
    }
}

void saveGrades() {
    ofstream file("grades.csv");
    for (auto &g : grades) {
        file << g.studentId << ";" << g.courseCode << ";"
             << g.semester << ";" << g.grade << endl;
    }
}

/* =======================
   FEATURE FUNCTIONS
   ======================= */

void listStudents(bool sorted = false, bool reverseOrder = false) {
    vector<Student> temp = students;

    if (sorted) {
        sort(temp.begin(), temp.end(), [](Student a, Student b) {
            return a.lastName < b.lastName;
        });
        if (reverseOrder) std::reverse(temp.begin(), temp.end());
    }

    for (auto &s : temp) {
        cout << s.id << " " << s.lastName << ", " << s.firstName
             << " " << s.phone << " " << s.email << endl;
    }
}

void listCoursesBySemester() {
    string sem;
    cout << "Enter semester: ";
    cin >> sem;

    for (auto &c : courses) {
        if (c.semester == sem) {
            cout << c.code << " (" << c.semester << ")" << endl;
        }
    }
}

void addStudent() {
    Student s;
    cout << "ID: "; cin >> s.id;
    cout << "Last name: "; cin >> s.lastName;
    cout << "First name: "; cin >> s.firstName;
    cout << "Phone: "; cin >> s.phone;
    cout << "Email: "; cin >> s.email;

    students.push_back(s);
    saveStudents();
}

void updateStudent() {
    int id;
    cout << "Enter student ID: ";
    cin >> id;

    for (auto &s : students) {
        if (s.id == id) {
            cout << "New phone: ";
            cin >> s.phone;
            cout << "New email: ";
            cin >> s.email;
            saveStudents();
            return;
        }
    }
    cout << "Student not found\n";
}

void searchStudentByLastName() {
    string lname;
    cout << "Enter last name: ";
    cin >> lname;

    for (auto &s : students) {
        if (s.lastName == lname) {
            cout << s.id << " " << s.firstName << " " << s.phone << " " << s.email << endl;
        }
    }
}

void addGrade() {
    string lname, code, sem;
    double grade;

    cout << "Student last name: ";
    cin >> lname;
    cout << "Course code: ";
    cin >> code;
    cout << "Semester: ";
    cin >> sem;
    cout << "Grade: ";
    cin >> grade;

    for (auto &s : students) {
        if (s.lastName == lname) {
            grades.push_back({s.id, code, sem, grade});
            saveGrades();
            return;
        }
    }
    cout << "Student not found\n";
}

void studentAverage() {
    string lname;
    cout << "Student last name: ";
    cin >> lname;

    int id = -1;
    for (auto &s : students)
        if (s.lastName == lname) id = s.id;

    double sum = 0;
    int count = 0;

    for (auto &g : grades) {
        if (g.studentId == id) {
            sum += g.grade;
            count++;
        }
    }

    if (count > 0)
        cout << "Average: " << sum / count << endl;
    else
        cout << "No grades found\n";
}

/* =======================
   MAIN MENU
   ======================= */

int main() {
    loadStudents();
    loadCourses();
    loadGrades();

    int choice;
    do {
        cout << "\n1 List students\n2 Sorted students\n3 List courses\n"
             << "4 Courses by semester\n5 Add student\n6 Update student\n"
             << "7 Search student\n8 Add grade\n9 Student average\n0 Exit\n";
        cin >> choice;

        switch (choice) {
            case 1: listStudents(); break;
            case 2: listStudents(true, false); break;
            case 3:
                for (auto &c : courses)
                    cout << c.code << " " << c.semester << endl;
                break;
            case 4: listCoursesBySemester(); break;
            case 5: addStudent(); break;
            case 6: updateStudent(); break;
            case 7: searchStudentByLastName(); break;
            case 8: addGrade(); break;
            case 9: studentAverage(); break;
        }
    } while (choice != 0);

    return 0;
}
