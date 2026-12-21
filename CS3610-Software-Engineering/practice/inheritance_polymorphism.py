class Vehicle:
    def __init__(self, make):
        self.make = make

    def move(self):
        print("Vehicle is moving...")


class Car(Vehicle):
    def __init__(self, make, model):
        super().__init__(make)
        self.model = model

    def move(self):
        print("Car is driving...")


class Motorcycle(Vehicle):
    def __init__(self, make, model):
        super().__init__(make)
        self.model = model

    def move(self):
        print("Motorcycle is riding...")


# car = Car("Toyota", "Camry")

# print(car.make + " " + car.model)
# car.move()

vehicles = [Car("Toyota", "Camry"), Motorcycle("Honda", "CBR")]

for vehicle in vehicles:
    vehicle.move()
