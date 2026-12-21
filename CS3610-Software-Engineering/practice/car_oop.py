class Car:
    wheels = 4

    def __init__(self, make, model, year):
        self.make = make
        self.model = model
        self.year = year
        self._speed = 0

    def accelerate(self):
        self._speed += 10

    def brake(self):

        self._speed -= 10

        if self._speed < 0:
            self._speed = 0

    @property
    def speed(self):
        return self._speed

    @speed.setter
    def speed(self, value):
        if value < 0:
            self._speed = 0
        else:
            self._speed = value

    def display_info(self):
        print(self.make, self.model, "(", self.year, ")")
        print("Speed:", self._speed)
        print("                                          ")

    def honk(self):
        print(self.make, self.model, "says: Beep beep!")

    def display_wheels(self):
        print(car.wheels)


cars = [
    Car("Toyota", "Camry", 2024),
    Car("Mercedes Benz", "GLE", 2026),
    Car("Dodge", "Charger", 2018),
]


# car.display_info()
# print("--------------------------------------------------------------------")
cars[0].accelerate()
cars[0].accelerate()
cars[0].brake()
cars[1].accelerate()
cars[1].accelerate()
cars[2].accelerate()
cars[2].accelerate()
cars[2].accelerate()
cars[2].accelerate()
cars[2].accelerate()
cars[2].accelerate()

for car in cars:
    print(car.speed)
# cars[0].display_info()
# cars[1].display_info()
# cars[2].display_info()

print("--------------------------------------------------------------------")

for car in cars:
    car.honk()
    

print("                                                                    ")

for car in cars:
    car.display_wheels()
    
car.speed = -50
print(car.speed)


