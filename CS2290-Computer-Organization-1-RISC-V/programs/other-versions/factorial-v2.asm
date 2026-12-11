	j		main

factorial:
	addi	sp,sp,-12
	sw		ra,8(sp)
	sw		fp,4(sp)
	li		a1,1
	ble		a0,a1,else
	sw		a0,0(sp)
	addi	a0,a0,-1
	jal		factorial
	lw		a1,0(sp)
	mul		a0,a0,a1
	j		fact_end	
else:
	li		a0,1
fact_end:
	lw		ra,8(sp)
	lw		fp,4(sp)
	addi	sp,sp,12
	ret		
main:
	mv		fp,sp
	li		a0,10
	jal		factorial
	li		a7,1
	ecall
	li		a7,10
	ecall
	
	