.data
name: .string "What's your name?  " #prompt to read user's name
age:  .string "What is your age? "
buffer_name: .space 50 #reserve 50 bytes for the user's name 
buffer_age: .space 3 #reserve 3 bytes for user's age


is: .string " is "
years: .string " years old."

.eqv print 4
.eqv read 8
.eqv exit 10

.macro printStr(%str)
       la a0, %str
       li a7,print
       ecall
.end_macro   

.macro readStr(%buffer,%len)
       la a0, %buffer
       li a1, %len    
       li a7,read
       ecall
.end_macro       

.text
.global main

main:

     #prompt and read name
     printStr(name)
     readStr(buffer_name, 50)
     
     #prompt and read age
     printStr(age)
     readStr(buffer_age, 3)
 
 
 
     #print the final output
 
     printStr(buffer_name) #Stephen
     printStr(is) #is
     printStr(buffer_age) #25
     printStr(years) #years old.
     
     li a7,exit #exit code
     ecall     
            