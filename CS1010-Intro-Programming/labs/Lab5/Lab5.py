print("1.")
print("Area = pir^2")
print("Perimeter = 2pir")
print("pi = 3.14")
print("r = 5.5")
print("Area = ", 3.14 * 5.5 * 5.5)
print("Perimeter = ", 2 * 3.14 * 5.5)

print()
print()
print("2.")
print("(9.5 x 4.5 - 2.5 x 3)/(45.5 - 3.5)")
print((9.5 * 4.5 - 2.5 * 3)/(45.5 - 3.5))

print()
print()
print("3.")
print("pi = 4 x (1 - 1/3 + 1/5 - 1/7 + 1/9 - 1/11)")
print("pi = " ,4*(1 - 1/3 + 1/5 - 1/7 + 1/9 - 1/11))

print()
print()
print("4.")
print("The discriminant of a quadratic equation ax^2 + bx + c = 0 is b^2 - 4ac")
print("The discriminant of a quadratic equation 3x^2 + 4x + 5 = 0 is 4^2 - 4(3)(5)")
print(4*4 - 4*3*5)

print()
print()
print("5.")
print("a = (v1 - v0)/t")
print("a = ", (10.5 - 5.6)/0.5)

print()
print()
print("6.")
print()
print()
print("<output>")
print()
print()
print("*  ***** *****")
print()
print()
print("*  *   * *   *")
print()
print()
print("*  *   * *   *")
print()
print()
print("*  *   * *   *")
print()
print()
print("*  ***** *****")
print()
print()
print("<end output>")

print()
print()
print("7.")
      
import turtle

turtle.pensize(3) # Set pen thickness to 3 pixels
turtle.penup() # Pull the pen up
turtle.goto(-170, -25)
turtle.pendown() # Pull the pen down
turtle.begin_fill() # Begin to fill color in a shape
turtle.color("green")
turtle.circle(30, steps = 3) # Draw a triangle
turtle.end_fill() # Fill the shape

turtle.penup()
turtle.goto(170, -25)
turtle.pendown()
turtle.begin_fill() # Begin to fill color in a shape
turtle.color("blue")
turtle.circle(30) # Draw a circle
turtle.end_fill() # Fill the shape

turtle.penup()
turtle.goto(-85, -25)
turtle.pendown()
turtle.begin_fill() # Begin to fill color in a shape
turtle.color("yellow")
turtle.circle(30, steps = 4) # Draw a square
turtle.end_fill() # Fill the shape



turtle.color("blue")
turtle.penup()
turtle.goto(-100, 50)
turtle.pendown()
turtle.write("Welcome to Python", 
  font = ("Times", 18, "bold"))
turtle.hideturtle()

turtle.done() 

