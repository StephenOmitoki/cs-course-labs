import math
import random
import sys

print("Main menu")
print()

print("1: Addition")
print()

print("2: Subtraction")
print()

print("3: Multiplication")
print()

print("4: Division")
print()

print("5: Exit")
print()

user= int( input("Enter a choice : "))
print()

 
number1 = random.randint(0,100)
number2 = random.randint(0,100)

if number1 < number2:
   number1, number2 = number2, number1


if user == 1:
    answer = int(input("What is " + str(number1) + "+" + str(number2) + "?: "))
    if number1 + number2 == answer:
       print("You are correct!")
    else:
       print("Your answer is wrong. The correct answer is", number1 + number2)

elif user ==2:   
    answer = int(input("What is " + str(number1) + "-" + str(number2) + "?: "))
    if number1 - number2 == answer:
       print("You are correct!")
    else:
       print("Your answer is wrong. The correct answer is", number1 - number2)

elif user ==3:   
    answer = int(input("What is " + str(number1) + "*" + str(number2) + "?: "))
    if number1 * number2 == answer:
       print("You are correct!")
    else:
       print("Your answer is wrong. The correct answer is", number1 * number2)

elif user ==4:   
    answer = int(input("What is " + str(number1) + "/" + str(number2) + "?: "))
    if number1 / number2 == answer:
       print("You are correct!")
    else:
       print("Your answer is wrong. The correct answer is", number1 / number2)

elif user ==5:
    print("Goodbye")
    sys.exit()
