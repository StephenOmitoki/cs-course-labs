 #
#  this implements the fibonacci function using the
#   recursive relation 
#               fib(n) = fib(n-1) + fib(n-2)
#				fib(1) = fib(0) = 1
#
# The code is a modification of the factorial
#
		j		main
fib:
	addi	sp,sp,-12  # allocate room on stack
	sw		ra,8(sp)   # save ra
	li		a1,1	
	ble		a0,a1,else # if n =1 or 0 return 1
	addi	a0,a0,-1   # compute n-1
	sw		a0,4(sp)   # save n-1
	jal		fib        # compute f(n-1)   
	sw		a0,0(sp)   # a0 =  fib(n-1), save it
	lw		a0,4(sp)   # reset a0 = n-1
	addi	a0,a0,-1   #  a0 = n-2
	jal 	fib        # compute fib(n-2)
	lw		a1,0(sp)   # a0 = fib(n-2) and a1 = fib(n-1)
	add		a0,a0,a1   # compute fib(n-2) + fib(n-1)
	j		fib_end    # done
else:
	li		a0,1
fib_end:
	lw		ra,8(sp)
	addi	sp,sp,12
	ret		
main:
	li		a0,6
	jal		fib
	li		a7,1
	ecall
	li		a7,10
	ecall
	
	
