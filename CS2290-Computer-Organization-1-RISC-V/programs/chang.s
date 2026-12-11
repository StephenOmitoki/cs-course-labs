.include "macro.s

.macro PRINT_INT
	li	a7,1
	ecall
.end_macro

.macro PRINT_CHAR(%ch)
	li	a0,%ch
	li	a7,11
	ecall
.end_macro

.macro EXIT
	li	a0,0
	li	a7,93
	ecall
.end_macro
		
.data

array:	.byte 1,2,3,4,5,6,7,8,9
EOA:

array1:	.half -1,-2,-3,-4,-5,-6,-7,-8,-9
EOA1:
.text
	la 	t0,array
	la	t1,EOA
	sub  	t1,t1,t0   # holds length of array since we are dealing with bytes
	
next:	beq	t1,zero,endLoop
	lb	a0,(t0)   # t0 holds address of first location of array
	PRINT_INT
	PRINT_CHAR('*')
	addi	t0,t0,1
	addi	t1,t1,-1	
	j	next
endLoop:
	
	la 	t0,array1
	la	t1,EOA1
	sub  	t1,t1,t0  
	srli	t1,t1,1  # holds length of array since we are dealing with half words
	
next1:	beq	t1,zero,endLoop1
	lb	a0,(t0)   # t0 holds address of first location of array
	PRINT_INT
	PRINT_CHAR(' ')
	addi	t0,t0,2	 # we need to move over two bytes because we are now using a half word
	addi	t1,t1,-1	
	j	next1
endLoop1:
	EXIT
