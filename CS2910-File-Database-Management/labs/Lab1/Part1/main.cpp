#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <string>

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
    string lastName;
    string firstName;
    string courseCode;
    double grade1;
    double grade2;
    double grade3;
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
    if (!file.is_open()) {
        cout << "Warning: students.csv not found.\n";
        return;
    }
    
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        Student s;
        string temp;

        getline(ss, temp, ';'); 
        if (temp.empty()) continue;
        s.id = stoi(temp);
        getline(ss, s.lastName, ';');
        getline(ss, s.firstName, ';');
        getline(ss, s.phone, ';');
        getline(ss, s.email, ';');

        students.push_back(s);
    }
    file.close();
}

void loadCourses() {
    courses.clear();
    ifstream file("courses.csv");
    if (!file.is_open()) {
        cout << "Warning: courses.csv not found.\n";
        return;
    }
    
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        Course c;
        string temp;

        getline(ss, c.code, ';');
        if (c.code.empty()) continue;
        
        getline(ss, c.semester, ';');
        getline(ss, temp, ';');
        
        try {
            if (!temp.empty()) {
                c.id = stoi(temp);
            } else {
                c.id = 0;
            }
        } catch (...) {
            c.id = 0;
        }

        courses.push_back(c);
    }
    file.close();
}

void loadGrades() {
    grades.clear();
    ifstream file("grades.csv");
    if (!file.is_open()) {
        cout << "Warning: grades.csv not found.\n";
        return;
    }
    
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        Grade g;
        string temp;

        try {
            getline(ss, temp, ';'); 
            if (temp.empty()) continue;
            g.studentId = stoi(temp);
            
            getline(ss, g.lastName, ';');
            getline(ss, g.firstName, ';');
            getline(ss, temp, ';');  
            
            getline(ss, temp, ';');
            g.grade1 = (temp == "na" || temp.empty()) ? 0 : stod(temp);
            
            getline(ss, temp, ';');
            g.grade2 = (temp == "na" || temp.empty()) ? 0 : stod(temp);
            
            getline(ss, temp);
            g.grade3 = (temp == "na" || temp.empty()) ? 0 : stod(temp);

            
            g.courseCode = "";

            grades.push_back(g);
        } catch (const exception& e) {
            continue;
        }
    }
    file.close();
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
    file.close();
}

void saveCourses() {
    ofstream file("courses.csv");
    for (auto &c : courses) {
        file << c.code << ";" << c.semester << ";" << c.id << endl;
    }
    file.close();
}

void saveGrades() {
    ofstream file("grades.csv");
    for (auto &g : grades) {
        file << g.studentId << ";" << g.lastName << ";" << g.firstName << ";na;";
        
        if (g.grade1 == 0) file << "na;"; else file << g.grade1 << ";";
        if (g.grade2 == 0) file << "na;"; else file << g.grade2 << ";";
        if (g.grade3 == 0) file << "na"; else file << g.grade3;
        
        file << endl;
    }
    file.close();
}

/* =======================
   FEATURE FUNCTIONS
   ======================= */

// 1) Output original list of all students
void listStudentsOriginal() {
    cout << "\n========== ALL STUDENTS (ORIGINAL ORDER) ==========\n";
    for (auto &s : students) {
        cout << "ID: " << s.id << " | " << s.lastName << ", " << s.firstName
             << " | Phone: " << s.phone << " | Email: " << s.email << endl;
    }
    cout << "===================================================\n";
}

// 2) Output list sorted by name (alphabetic and reverse)
void listStudentsSorted(bool reverse = false) {
    vector<Student> temp = students;
    
    sort(temp.begin(), temp.end(), [](Student a, Student b) {
        if (a.lastName != b.lastName)
            return a.lastName < b.lastName;
        return a.firstName < b.firstName;
    });
    
    if (reverse) std::reverse(temp.begin(), temp.end());
    
    cout << "\n========== STUDENTS SORTED " << (reverse ? "(REVERSE)" : "(A-Z)") << " ==========\n";
    for (auto &s : temp) {
        cout << "ID: " << s.id << " | " << s.lastName << ", " << s.firstName
             << " | Phone: " << s.phone << " | Email: " << s.email << endl;
    }
    cout << "===================================================\n";
}

// 3) Output original list of all courses
void listCoursesOriginal() {
    cout << "\n========== ALL COURSES (ORIGINAL ORDER) ==========\n";
    for (auto &c : courses) {
        cout << "Code: " << c.code << " | Semester: " << c.semester 
             << " | ID: " << c.id << endl;
    }
    cout << "==================================================\n";
}

// 4) Output list of all courses for specific semester
void listCoursesBySemester() {
    string sem;
    cout << "Enter semester (e.g., winter, fall): ";
    cin.ignore();
    getline(cin, sem);

    cout << "\n========== COURSES FOR " << sem << " ==========\n";
    bool found = false;
    for (auto &c : courses) {
        if (c.semester == sem) {
            cout << "Code: " << c.code << " | Semester: " << c.semester 
                 << " | ID: " << c.id << endl;
            found = true;
        }
    }
    if (!found) {
        cout << "No courses found for this semester.\n";
    }
    cout << "==================================================\n";
}

// 5) Output list of courses for semester sorted by course name
void listCoursesBySemesterSorted(bool reverse = false) {
    string sem;
    cout << "Enter semester (e.g., winter, fall): ";
    cin.ignore();
    getline(cin, sem);

    vector<Course> filtered;
    for (auto &c : courses) {
        if (c.semester == sem) {
            filtered.push_back(c);
        }
    }

    sort(filtered.begin(), filtered.end(), [](Course a, Course b) {
        return a.code < b.code;
    });

    if (reverse) std::reverse(filtered.begin(), filtered.end());

    cout << "\n========== COURSES FOR " << sem << " SORTED " 
         << (reverse ? "(Z-A)" : "(A-Z)") << " ==========\n";
    for (auto &c : filtered) {
        cout << "Code: " << c.code << " | Semester: " << c.semester 
             << " | ID: " << c.id << endl;
    }
    if (filtered.empty()) {
        cout << "No courses found for this semester.\n";
    }
    cout << "==================================================\n";
}
// 6a) Add new student
void addStudent() {
    Student s;
    cout << "\n--- ADD NEW STUDENT ---\n";
    cout << "ID: "; 
    cin >> s.id;
    cin.ignore();
    
    cout << "Last name: "; 
    getline(cin, s.lastName);
    
    cout << "First name: "; 
    getline(cin, s.firstName);
    
    cout << "Phone: "; 
    getline(cin, s.phone);
    
    cout << "Email: "; 
    getline(cin, s.email);

    students.push_back(s);
    saveStudents();
    cout << "Student added successfully!\n";
}

// 6b) Add new course
void addCourse() {
    Course c;
    cout << "\n--- ADD NEW COURSE ---\n";
    cout << "Course code: ";
    cin.ignore();
    getline(cin, c.code);
    
    cout << "Semester: ";
    getline(cin, c.semester);
    
    cout << "Course ID: ";
    cin >> c.id;

    courses.push_back(c);
    saveCourses();
    cout << "Course added successfully!\n";
}

// 6c) Add grade for course
void addGradeForCourse() {
    string lname, code;
    double gradeValue;

    cout << "\n--- ADD GRADE ---\n";
    cout << "Student last name: ";
    cin.ignore();
    getline(cin, lname);
    
    cout << "Course code: ";
    getline(cin, code);
    
    cout << "Grade: ";
    cin >> gradeValue;

    // Find student
    Student* student = nullptr;
    for (auto &s : students) {
        if (s.lastName == lname) {
            student = &s;
            break;
        }
    }

    if (student == nullptr) {
        cout << "Student not found!\n";
        return;
    }

    // Find or create grade record
    Grade* gradeRecord = nullptr;
    for (auto &g : grades) {
        if (g.studentId == student->id) {
            gradeRecord = &g;
            break;
        }
    }

    if (gradeRecord == nullptr) {
        Grade newGrade;
        newGrade.studentId = student->id;
        newGrade.lastName = student->lastName;
        newGrade.firstName = student->firstName;
        newGrade.courseCode = code;
        newGrade.grade1 = gradeValue;
        newGrade.grade2 = 0;
        newGrade.grade3 = 0;
        grades.push_back(newGrade);
    } else {
        // Add to next available slot
        if (gradeRecord->grade1 == 0) gradeRecord->grade1 = gradeValue;
        else if (gradeRecord->grade2 == 0) gradeRecord->grade2 = gradeValue;
        else if (gradeRecord->grade3 == 0) gradeRecord->grade3 = gradeValue;
        else {
            cout << "Student already has 3 grades. Cannot add more.\n";
            return;
        }
        gradeRecord->courseCode = code;
    }

    saveGrades();
    cout << "Grade added successfully!\n";
}



/* =======================
   MAIN MENU
   ======================= */

int main() {
    cout << "Loading data files...\n";
    loadStudents();
    loadCourses();
    loadGrades();
    cout << "Data loaded successfully!\n\n";

    int choice;
    do {
        cout << "\n============ STUDENT DATABASE SYSTEM ============\n";
        cout << "1.  List all students (original order)\n";
        cout << "2.  List students sorted A-Z\n";
        cout << "3.  List students sorted Z-A\n";
        cout << "4.  List all courses (original order)\n";
        cout << "5.  List courses by semester\n";
        cout << "6.  List courses by semester sorted A-Z\n";
        cout << "7.  List courses by semester sorted Z-A\n";
        cout << "8.  Add new student\n";
        cout << "9.  Add new course\n";
        cout << "10. Add grade for course\n";
        cout << "11. Update student info\n";
        cout << "12. Search course by code\n";
        cout << "13. Search student by last name\n";
        cout << "14. Search student by phone\n";
        cout << "15. Calculate student average\n";
        cout << "16. Calculate student average for term\n";
        cout << "17. Calculate course average\n";
        cout << "0.  Exit\n";
        cout << "=================================================\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: listStudentsOriginal(); break;
            case 2: listStudentsSorted(false); break;
            case 3: listStudentsSorted(true); break;
            case 4: listCoursesOriginal(); break;
            case 5: listCoursesBySemester(); break;
            case 6: listCoursesBySemesterSorted(false); break;
            case 7: listCoursesBySemesterSorted(true); break;
            case 8: addStudent(); break;
            case 9: addCourse(); break;
            case 10: addGradeForCourse(); break;
            case 11: updateStudent(); break;
            case 12: searchCourseByCode(); break;
            case 13: searchStudentByLastName(); break;
            case 14: searchStudentByPhone(); break;
            case 15: calculateStudentAverage(); break;
            case 16: calculateStudentAverageForTerm(); break;
            case 17: calculateCourseAverage(); break;
            case 0: cout << "Exiting program. Goodbye!\n"; break;
            default: cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 0);

    return 0;
}