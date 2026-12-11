# -*- coding: utf-8 -*-
"""
Created on Tue Jan 20 10:08:08 2026

"""

# =======================
# IMPORTS
# =======================

import csv              # CSV file handling
from typing import List # Type hints (optional, but good practice)

# =======================
# GLOBAL DATA STORAGE
# =======================

students: List[dict] = []
courses: List[dict] = []
grades: List[dict] = []

# =======================
# FILE LOADING FUNCTIONS
# =======================

def load_students():
    students.clear()
    try:
        with open("students.csv", newline="") as f:
            reader = csv.reader(f, delimiter=';')
            for row in reader:
                if not row:
                    continue
                students.append({
                    "id": int(row[0]),
                    "lastName": row[1],
                    "firstName": row[2],
                    "phone": row[3],
                    "email": row[4]
                })
    except FileNotFoundError:
        print("Warning: students.csv not found.")


def load_courses():
    courses.clear()
    try:
        with open("courses.csv", newline="") as f:
            reader = csv.reader(f, delimiter=';')
            for row in reader:
                if not row:
                    continue
                courses.append({
                    "code": row[0],
                    "semester": row[1],
                    "id": int(row[2]) if row[2] else 0
                })
    except FileNotFoundError:
        print("Warning: courses.csv not found.")


def load_grades():
    grades.clear()
    try:
        with open("grades.csv", newline="") as f:
            reader = csv.reader(f, delimiter=';')
            for row in reader:
                if not row:
                    continue
                grades.append({
                    "studentId": int(row[0]),
                    "lastName": row[1],
                    "firstName": row[2],
                    "courseCode": "",
                    "grade1": 0 if row[4] == "na" else float(row[4]),
                    "grade2": 0 if row[5] == "na" else float(row[5]),
                    "grade3": 0 if row[6] == "na" else float(row[6])
                })
    except FileNotFoundError:
        print("Warning: grades.csv not found.")

# =======================
# FILE SAVE FUNCTIONS
# =======================

def save_students():
    with open("students.csv", "w", newline="") as f:
        writer = csv.writer(f, delimiter=';')
        for s in students:
            writer.writerow([
                s["id"], s["lastName"], s["firstName"],
                s["phone"], s["email"]
            ])


def save_courses():
    with open("courses.csv", "w", newline="") as f:
        writer = csv.writer(f, delimiter=';')
        for c in courses:
            writer.writerow([c["code"], c["semester"], c["id"]])


def save_grades():
    with open("grades.csv", "w", newline="") as f:
        writer = csv.writer(f, delimiter=';')
        for g in grades:
            writer.writerow([
                g["studentId"],
                g["lastName"],
                g["firstName"],
                "na",
                "na" if g["grade1"] == 0 else g["grade1"],
                "na" if g["grade2"] == 0 else g["grade2"],
                "na" if g["grade3"] == 0 else g["grade3"]
            ])

# =======================
# FEATURE FUNCTIONS
# =======================

def list_students_original():
    print("\n=== ALL STUDENTS ===")
    for s in students:
        print(f'{s["id"]} | {s["lastName"]}, {s["firstName"]} | {s["phone"]} | {s["email"]}')


def list_students_sorted(reverse=False):
    temp = sorted(
        students,
        key=lambda s: (s["lastName"], s["firstName"]),
        reverse=reverse
    )
    for s in temp:
        print(f'{s["id"]} | {s["lastName"]}, {s["firstName"]}')


def add_student():
    print("\n--- ADD STUDENT ---")
    s = {
        "id": int(input("ID: ")),
        "lastName": input("Last name: "),
        "firstName": input("First name: "),
        "phone": input("Phone: "),
        "email": input("Email: ")
    }
    students.append(s)
    save_students()
    print("Student added.")


def add_course():
    print("\n--- ADD COURSE ---")
    c = {
        "code": input("Course code: "),
        "semester": input("Semester: "),
        "id": int(input("Course ID: "))
    }
    courses.append(c)
    save_courses()
    print("Course added.")


def add_grade():
    lname = input("Student last name: ")
    code = input("Course code: ")
    value = float(input("Grade: "))

    student = next((s for s in students if s["lastName"] == lname), None)
    if not student:
        print("Student not found.")
        return

    record = next((g for g in grades if g["studentId"] == student["id"]), None)

    if not record:
        grades.append({
            "studentId": student["id"],
            "lastName": student["lastName"],
            "firstName": student["firstName"],
            "courseCode": code,
            "grade1": value,
            "grade2": 0,
            "grade3": 0
        })
    else:
        if record["grade1"] == 0:
            record["grade1"] = value
        elif record["grade2"] == 0:
            record["grade2"] = value
        elif record["grade3"] == 0:
            record["grade3"] = value
        else:
            print("Maximum grades reached.")
            return
        record["courseCode"] = code

    save_grades()
    print("Grade added.")

# =======================
# MAIN MENU
# =======================

def main():
    print("Loading data...")
    load_students()
    load_courses()
    load_grades()
    print("Done.")

    while True:
        print("""
1. List students
2. List students A-Z
3. List students Z-A
4. Add student
5. Add course
6. Add grade
0. Exit
""")
        choice = input("Choice: ")

        if choice == "1":
            list_students_original()
        elif choice == "2":
            list_students_sorted(False)
        elif choice == "3":
            list_students_sorted(True)
        elif choice == "4":
            add_student()
        elif choice == "5":
            add_course()
        elif choice == "6":
            add_grade()
        elif choice == "0":
            print("Goodbye.")
            break
        else:
            print("Invalid choice.")

if __name__ == "__main__":
    main()
