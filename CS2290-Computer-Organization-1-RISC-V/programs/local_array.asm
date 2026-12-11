.eqv	N,12
.text
	j	main	
init_array:
 #  a0= address of array, a1 = N
	li		t0,0
	mv		t1,a1  # a1 = N
for:
	bgt		t0,t1,end_for
	sw		t0,(a0)
	addi	a0,a0,4
	addi	t0,t0,1
	j		for
end_for:
	ret
bar:
#  returns arr[4] in a0
	li		t6,N		# t6 = # bytes for array
	slli	t6,t6,2		# arr of N words
	neg		t6,t6
	add 	sp,sp,t6 	# allocate room for array		
	mv 		a0,sp		#a0 <- address of arr
	addi	sp,sp,-4	# we must save ra
	sw		ra,(sp)		# we could use PUSH(ra)
	li		a1,N
	jal		init_array
	lw		ra,(sp)		# restore ra
	addi	sp,sp,4		# we could use POP(ra)
	lw		a0, 16(sp)		# we get out userid
	neg		t6,t6
	add		sp,sp,t6	# free local storage
	ret
main:
	jal		bar
	li		a7,1
	ecall
	li		a7,10
	ecall
		
