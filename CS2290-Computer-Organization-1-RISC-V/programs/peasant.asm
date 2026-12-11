#
# RussianMultiply(n, m):
#
#  accumulator = 0
#  while n > 1:
#
#   if n is even:
#        n = n/2;  m = m*2
#    else:
#        n = (n-1)/2;  accumulator = accumulator + m;  m = m*2
#   return accumulator + m
#
.macro PRINT_INT
	li	a7,1
	ecall
.end_macro

.data

N:	.word	144
M:	.word	144
.text
	li	t6,0 # t6 = accumulator
	lw	t0,N
	lw	t1,M
	li	t3,1 # t3 = one constant
next:	beq	t0,t3,done
	andi	t2,t0,1
	bne	t2,zero,odd
even:	srli	t0,t0,1
	slli	t1,t1,1
	j	next	
odd:	sub	t0,t0,t3
	srli	t0,t0,1
	add	t6,t6,t1
	slli	t1,t1,1
	j	next
done:	add	a0,t6,t1
	PRINT_INT
