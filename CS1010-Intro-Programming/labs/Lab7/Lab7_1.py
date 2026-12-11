import math

try:
    temp = int(input("Enter Temperature : "))
    
    if temp <= 30:
       print ("too cold")

    elif temp >= 100:
       print ("too hot")

    else:
       print ("just right")
       
except ValueError:
    print("Wrong Entry ... !!!")
    

