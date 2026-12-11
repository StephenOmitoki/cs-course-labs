
print("------------------------------------------------")
print("Employees:")
print("------------------------------------------------")
print("Select one of the following:")
print("1) Add a new employee")
print("2) Search for an employee")
print("3) Remove an employee")
print("4) Display employees")
print("5) Exit")
print("------------------------------------------------")

ListEmp = list()

# Check if ID already exists in the database
def id_exists(emp_id):
    with open("database.txt", "r") as myFile:
        for line in myFile:
            fields = line.strip().split(":")
            if fields[0] == emp_id:
                return True
    return False

# Check if department exists in the department file
# Check if department exists in the department file
def department_exists(department):
    try:
        with open("department.txt", "r") as myFile:
            for line in myFile:
                if line.strip() == department:  # Compare department directly
                    return True
        return False  # Department not found
    except FileNotFoundError:
        print("Department file not found.")
        return False


# Add a new employee
def AddNew():
    emp_id = input("Enter the Employee's ID: ").strip()
    id = emp_id.isnumeric();
    if not id:
        print("Employee ID cannot be empty.")
        emp_id = input("Enter the Employee's ID: ").strip()

    if id_exists(emp_id):
        print("ID already exists! Employee not added. Please retry.")
        return

    while True:
        department = input("Enter the Employee's Department: ").strip()
        emp_department = department.isalpha()
        if not emp_department:
            print("Department cannot be empty.")
            department = input("Enter the Employee's Department: ").strip()
            continue

        if department_exists(department):
            break
        print("Department does not exist. Please retry.")

    firstname = input("Enter the Employee's First Name: ").strip()
    emp_Firstname = firstname.isalpha()

    if not emp_Firstname:
        print("First Name cannot be empty.")
        firstname = input("Enter the Employee's First Name: ").strip()

    lastname = input("Enter the Employee's Last Name: ").strip()
    emp_Lastname = lastname.isalpha()
    if not emp_Lastname:
        print("Last Name cannot be empty.")
        lastname = input("Enter the Employee's First Name: ").strip()

    with open("database.txt", "a") as outfile:
        outfile.write(f"{emp_id}:{firstname}:{lastname}:{department}\n")

    print("Employee added successfully.")


# Search for an employee by ID
def SearchID():
    emp_id = input("Enter the Employee ID to search: ")
    with open("database.txt", "r") as myFile:
        for line in myFile:
            fields = line.strip().split(":")
            if fields[0] == emp_id:
                print(f"Employee found: ID={fields[0]}, Name={fields[1]} {fields[2]}, Department={fields[3]}")
                return
    print("The ID does not exist!")

# Remove an employee by ID
def RemoveEmployee():
    emp_id = input("Enter the Employee ID to remove: ")
    found = False
    updated_list = []
    with open("database.txt", "r") as myFile:
        for line in myFile:
            fields = line.strip().split(":")
            if fields[0] == emp_id:
                found = True
            else:
                updated_list.append(line.strip())
    
    if found:
        with open("database.txt", "w") as myFile:
            for record in updated_list:
                myFile.write(record + "\n")
        print("Employee removed successfully.")
    else:
        print("The ID does not exist!")

# Display all employees
def DisplayDB():
    try:
        with open("database.txt", "r") as myFile:
            for line in myFile:
                fields = line.strip().split(":")
                print(f"{fields[0]}:{fields[1]}:{fields[2]}:{fields[3]}")
    except FileNotFoundError:
        print("No employee database found.")

# Main menu loop
while True:
    val = input("Enter your value: ")
    if val == "1":
        AddNew()
    elif val == "2":
        SearchID()
    elif val == "3":
        RemoveEmployee()
    elif val == "4":
        DisplayDB()
    elif val == "5":
        DisplayDB()
        print("Exited!!")
        break
    else:
        print("Invalid choice. Please try again.")
