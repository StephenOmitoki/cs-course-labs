main:
	li a0, 2
	li a1, 13
	jal roll
	li a7,1
	ecall
	
	li a7, 10
	ecall
	
roll: 
       mv t0, a0
       sub t1, a1, a0
       li a0, 0
       mv a1, t1
       li a7, 42
       ecall
       add a0, a0, t0
       ret