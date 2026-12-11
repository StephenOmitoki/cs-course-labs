.data

.macro push2(%reg)
	addi sp, sp, -4
	sw %reg, 0(sp)
.end_macro

.macro pop2
	lw zero, 0(sp)
	addi sp, sp, 4
.end_macro

.macro top2(%reg)
	lw %reg, 0(sp)
.end_macro

.macro print_int(%reg)
	mv a0, %reg
	li a7, 1
	ecall
.end_macro

.macro nl
	li a0, '\n'
	li a7, 11
	ecall
.end_macro	

.text
	li a0, 1
	push2(a0)
	addi a0, a0, 1
	push2(a0)
	addi a0, a0,1
	push2(a0)
	top2(a0)
	print_int(a0)
	nl
	pop2
	top2(a0)
	print_int(a0)
	nl
	pop2
	top2(a0)
	print_int(a0)
	nl																																																								