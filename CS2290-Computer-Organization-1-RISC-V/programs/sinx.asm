.eqv	N, 9
.eqv	read_dbl, 7
.eqv	print_dbl,3
.data
#
#  estimates sin(x) based on the following
#  expansion
#  sin(x) ~ x -x^3/3! + x^5/5! - x^7/7! + x^9/9! 
# 
# try it with pi/2 = 1.57079632679489661922
#
.text
	li			a7,read_dbl
	ecall					# x = fa0 
	fmv.d		fa1,fa0		# xp = fa1
	li			s0,1		# fact = s0
	li			s1,1		# sign = s1
	fmv.d		fa2,fa1		# sinx = fa2
   		
	li			t0,3		# i = t0
	li			t1,N
for:
	bge			t0,t1,done_for
	neg			s1,s1		# sign = -sign
	addi		t2,t0,-1
	mul			s0,s0,t2
	mul			s0,s0,t0    #  fact *= i*(i-)
	fmul.d		fa1,fa1,fa0
	fmul.d		fa1,fa1,fa0 #  xp *= x*x
	fcvt.d.w	fa3,s0		
	fdiv.d		fa3,fa1,fa3 #  xp/fact
	fcvt.d.w	fa4,s1
	fmul.d		fa3,fa4,fa3 # sign*xp/fact
	fadd.d		fa2,fa2,fa3
	addi		t0,t0,2
	j			for
done_for:
	fmv.d		fa0,fa2
	li			a7,print_dbl
	ecall
	
	
	