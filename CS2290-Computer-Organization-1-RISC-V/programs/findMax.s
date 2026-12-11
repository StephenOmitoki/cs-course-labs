.data

.eqv MAX, 10

numbers: .word 7,6,5,23,45,4,1,2,3,99
mess:    .string "largest is "

.text


main: 
	la a0, numbers
	li a1, MAX
	jal ra, findMax
	mv t0, a0
	
	la a0, mess
	li a7, 4
	ecall
	
	mv a0, t0
	li a7, 1
	ecall
	
	li a0, '\n'
	li a7, 11
	
	li a7, 10
	ecall
	
findMax: 
	lw t0, (a0)
	li t1, 1
	addi a0, a0, 4
	
for:	
	bge t1, a1, endfor
	lw  t2, (a0)
	bgt t0, t2, skip
	mv  t0, t2
skip:  
        addi t1,t1, 1
        addi a0, a0, 4
        j for
endfor:	
 	mv a0, t0
 	ret        				