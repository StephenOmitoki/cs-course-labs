.macro PUSH(%reg)
	addi	sp,sp,-4 # values stored in little-endian format
	sw	%reg,0(sp)
.end_macro

.macro POP(%reg)
	lw	%reg,0(sp)
	addi,sp,sp,4   # values stored in little-endian format
.end_macro

.text
	PUSH(a0)
	PUSH(a1)
	PUSH(a2)
	POP(a2)
	POP(a1)
	POP(a0)
#
# with push /pop
#
	addi	sp,sp,-12 # 3 words
 	sw		a0,8(sp)
 	sw		a1,4(sp)
 	sw		a2,0(sp)
#
#  retrieve
#	
	lw		a2,0(sp)
	lw		a1,4(sp)
	lw		a2,8(sp)
	addi	sp,sp,12 # deallocate stack space. why?