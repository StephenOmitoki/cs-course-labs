.data
promptN:     .string "Enter number of elements (2-20): "
promptNum:   .string "Enter number "
numLabel:    .string " : "
sumMsg:      .string "Sum of even numbers: "
arr:         .space 80                #20 integers x 4 bytes
N:           .word  0


.text
.global main


.macro  print_string (%str)
	la a0, %str
	li a7, 4
	ecall
.end_macro	

.macro read_int(%var)
	li  a7, 5
	ecall
	la t0, %var
	sw a0, 0(t0)
.end_macro

main: 

read_N:
        print_string(promptN)
        read_int(N)
        lw t1, N
        li t2, 2
        
        blt t1, t2, read_N
        li t2, 20
        
        bgt t1, t2, read_N
        
	li t6, 0
	li t0, 0
	la s0, arr
	
for_loop:
 	lw t1, N
 	bge t0, t1, print_sum
 	
 	print_string(promptNum)
 	mv a0, t0
 	li a7, 1
 	ecall
 	print_string(numLabel)
 	
 	li a7, 5
 	ecall
 	
 	slli t2, t0, 2
 	add t3, s0, t2
 	sw a0, 0(t3)
 	andi t4, a0, 1
 	bne t4, zero, skip
 	add t6,t6,a0
 
 skip:	addi t0, t0, 1
        j for_loop
 
 print_sum: 
        print_string(sumMSg)
        mv a0, t6
        li a7, 1
        ecall
        
        li a7, 10
        ecall
                    
 	
 	
 	
 		        								        									        								        								