class Person:
    def __init__(self, name, age):
        self.name = name
        self.age = age

    # instructor = Person("Anna", 20)
    # print("My name is " + instructor.name)
    # print("My age is " + str(instructor.age))

    print("---------------------------------------------")

    def introduceyourself(self):
        print("My name is " + self.name)
        print("My age is " + str(self.age))


instructor = Person("Hanna", 25)
instructor.introduceyourself()
