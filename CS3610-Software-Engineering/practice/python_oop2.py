class Student:
    pass


student1 = Student()


class Student:
    def __init__(self, name, age, program):
        self.name = name
        self.age = age
        self.program = program

    def introduce(self):
        print("My name is", self.name)
        print("I am", self.age, "years old")
        print("I study", self.program)
        print("                           ")

    def study(self):
        print(self.name, "is studying...")

    def birthday(self):
        self.age += 1
        print(self.name, " is ", self.age, "years old today.")

    def change_program(self, new_program):
        self.program = new_program


student1 = Student("Stephen", 20, "Computer Science")
student1.introduce()
student1.study()
print("                                          ")


student1.birthday()
print("                                          ")

student1.change_program("Software Engineering")
print(student1.program)
print("                                          ")

# ------------------------------------------------------------------------------------------

print(
    "-----------------------------------------------------------------------------------"
)

print("                                          ")


student2 = Student("Johanny", 23, "Law")
student2.introduce()
student2.study()
print("                                          ")

student2.birthday()

print("                                          ")

# ------------------------------------------------------------------------------------------

print(
    "-----------------------------------------------------------------------------------"
)

print("                                          ")

students = [
    Student("Stephen", 20, "Computer Science"),
    Student("John", 21, "Software Engineering"),
    Student("Sarah", 19, "Mathematics"),
]

for student in students:
    student.introduce()
