.macro PUSH(%reg)
	addi	sp,sp,-4 # values stored in little-endian format
	sw	%reg,0(sp)
.end_macro

.macro POP(%reg)
	lw	%reg,0(sp)
	addi,sp,sp,4   # values stored in little-endian format
.end_macro

.text
	li	t0,20
for:
	beqz t0,done_for
	PUSH(t0)
	addi	t0,t0,-1
	j	for
done_for:
y