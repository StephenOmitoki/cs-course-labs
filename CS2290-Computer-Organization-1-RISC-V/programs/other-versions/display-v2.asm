.macro push (%reg)
	addi	sp,sp,-4
	sw		%reg,(sp)
.end_macro

.macro pop (%reg)
	lw		%reg,(sp)
	addi	sp,sp,4
.end_macro	

		.eqv rightDisplay,  0xffff0010
		.eqv sleep,32
.data
eight:	.byte  0x7f
seven:  .byte  0x07
six:	.byte  0x7d
five:	.byte  0x6d
four:	.byte  0x66
three:	.byte  0x4f
two:	.byte  0x5b
one:	.byte  0x06
nulla:	.byte  0x3f
.text
	li		t0,9
	li		t1,0
	la		a0,eight
	li 		a1,rightDisplay
count_down:
	bge 	t1,t0,done_for
	lb		a2,(a0)
	sb		a2,(a1)
# sleep 
	push(a0)
	li		a0,1000
	li		a7,sleep
	ecall
	pop(a0)	
	addi	a0,a0,1
	addi	t1,t1,1
	j	count_down
done_for:
	mv	zero,zero	

	
	
