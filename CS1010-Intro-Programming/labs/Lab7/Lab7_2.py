print(format("Miles", "15s") , format("Kilometers", "15s"))

print("----------------------------")

for i in range (1,11):
    print(format(i,"<15d"),format(float(i * 1.609),"<15.3f"))
    
