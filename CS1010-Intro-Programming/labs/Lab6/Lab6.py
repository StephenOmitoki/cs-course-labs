import math
print()

print("1")
print()

width = float(input("Enter the width of a rectangle : "))
print()
length = float(input("Enetr the height of a rectangle : "))
print()
perimeter = 2*(length + width)
area = length * width
tmp = ((length**2) + (width**2))
diagonal = math.sqrt(tmp)
print("The perimeter is " , perimeter)
print("The area is " , area)
print("The diagonal is " , diagonal)

print()

print("2")
print()

x1 = float(input("Enter the x-coordinate for point1 : "))
print()
y1 = float(input("Enter the y-coordinate for point1 : "))
print()
x2 = float(input("Enter the x-coordinate for point2 : "))
print()
y2 = float(input("Enter the y-coordinate for point2 : "))
print()
tmp1 = y2-y1
tmp2 = x2-x1
slope = tmp1/tmp2
print("The slope for the line that connects two points(4.5, -5.5) and (6.6, -6.5) is " ,(format( slope, '10.5f')))
print()

print("3")
print()

finalaccountvalue = (input("Enter final account value : "))
print()
annualinterestrate = float(input("Enter annual interest in percent: "))
print()
years = input("Enter number of years : ")
print()

monthlyinterestrate = annualinterestrate/12
tmp1 = (1+monthlyinterestrate)**12
tmp2 = finalaccountvalue/tmp1

print("Initial deposit value is " , float(tmp2))
print()
