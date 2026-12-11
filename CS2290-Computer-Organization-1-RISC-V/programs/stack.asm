.macro PUSH(%reg)
	addi	sp,sp,-4 # values stored in little-endian format
	sw	%reg,0(sp)
.end_macro

.macro POP(%reg)
	lw	%reg,0(sp)
	addi,sp,sp,4   # values stored in little-endian format
.end_macro
#
# alternate impl of stack ops
#
.macro PUSH2(%reg)
	addi	sp,sp,-4 # values stored in little-endian format
	sw	%reg,0(sp)
.end_macro

.macro POP2
	lw	zero,0(sp)
	addi,sp,sp,4   # values stored in little-endian format
.end_macro

.macro TOP2(%reg)
	lw  %reg,0(sp)
.end_macro

.macro PRINT_INT(%reg)
	mv a0,%reg
	li a7,1
	ecall
.end_macro

.macro NL
	li	a0,'\n'
	li	a7,11
	ecall
.end_macro

.text
	li		a0,1
	PUSH2(a0)
	addi	a0,a0,1
	PUSH2(a0)
	addi	a0,a0,1
	PUSH2(a0)
	TOP2(a0)
	PRINT_INT(a0)
	NL
	POP2
	TOP2(a0)
	PRINT_INT(a0)
	NL
	POP2
	TOP2(a0)
	PRINT_INT(a0)
	NL
	
	
	
