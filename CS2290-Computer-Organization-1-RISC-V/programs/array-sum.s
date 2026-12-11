.data
.space 20
numbers: .word 10,20,30,40,50 #Array of 5 integers
.text
.global start
start:

       la t0, numbers #t0 points to start of array numbers
       li t1, 0   #index
       li t2, 5   #number of elements
       li a0, 0   #accumulator
 
loop:
       lw t3, 0(t0) #load first word into t3
       add a0,a0, t3 #add word into acc
       
       addi t0, t0, 4 #increase pointer by 4 bytes to point to next element
       addi t1, t1, 1 # increase index counter by 1
       
       blt t1, t2, loop #loop as long as index < 5
       
end:
       j end       
  
