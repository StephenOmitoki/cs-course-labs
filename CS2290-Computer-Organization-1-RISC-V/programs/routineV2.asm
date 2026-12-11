#
#   routine example
# 	
main:
	li		a0,2
	li		a1,12
#	jal		roll
#
# another way to jump to a function
#
	auipc	ra,0
	addi	ra,ra,12
	j		roll
	li		a7,1
	ecall
	
	li		a7,10
	ecall
	
# roll ( a0 = lower bound, a1 = upper bound )
# roll value returned in a0
roll:
	mv		t0,a0  # save these before syscall
	addi 	a1,a1,1	
	sub		t1,a1,a0
	li		a0,0
	mv		a1,t1
	li		a7,42
	ecall
	add		a0,a0,t0
	ret	