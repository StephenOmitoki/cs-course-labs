.text
	j	main	
init_date:
 #  a0= address of struct
	li		t0,25 #year
	sw		t0,(a0)
	li		t0,11 #month
	sw		t0,4(a0)
	li		t0,3  #day
	sw		t0,8(a0)
	ret
get_day:
#  returns day in a0
	addi 	sp,sp,-12 	# allocate room for struct (3 * int = word)		
	mv 		a0,sp		#a0 <- address of struct
	addi	sp,sp,-4	# we must save ra
	sw		ra,(sp)		# we could use PUSH(ra)
	jal		init_date
	lw		ra,(sp)		# restore ra
	addi	sp,sp,4		# we could use POP(ra)
	lw		a0, 8(sp)		# we get out day
	addi	sp,sp,12	# free local storage
	ret
main:
	jal		get_day
	li		a7,1
	ecall
	li		a7,10
	ecall