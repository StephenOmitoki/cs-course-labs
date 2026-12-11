import math

print("Degree   Sin     Cos")
print ("  ", end = '')

print()
print("------------------------------------------")

for i in range (0,361, 10):
    print(format(i,"4d"),  format(math.sin(i*math.pi/180),"15.4f"), format(math.cos(i*math.pi/180),"15.4f"))
        
