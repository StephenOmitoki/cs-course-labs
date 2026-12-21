# -*- coding: utf-8 -*-
"""
Spyder Editor

This is a temporary script file.
"""

first = "Stephen"
last = "Omitoki"

name = first + " " + last
print(name)

print("                ")

# age = int (input ("Enter age: "))
# print(age)

age = 50

print("                ")

if age >= 18:
    print("Adult")
else:
    print("Not Adult")

print("                ")

for i in range(5):
    print(i)

print("                ")

for i in range(2, 7):
    print(i)

print("                ")

for i in range(2, 10, 2):
    print(i)

print("                ")

for i in range(10, 0, -1):
    print(i)

print("                ")

for i in range(1, 11, 1):
    print(i)

print("                ")

numbers = [10, 20, 30, 40]

for number in numbers:
    print(number)

print("                ")

for i, number in enumerate(numbers):
    print(i, number)

print("                ")

numbers = [10, 20, 30]

it = iter(numbers)

print(next(it))
print(next(it))
print(next(it))

print("                ")

i = 0

while i < 5:
    print(i)
    i += 1

print("                ")
