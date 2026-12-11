.text
	j	main
	
get_uid:
	li		t0,0xa
	sw		t0,(a0)
	ret
	
foo:
	addi	sp,sp,-4 	# allocate userid
	mv 		a0,sp		#a0 <- address of userid
	addi	sp,sp,-4	# we must save ra
	sw		ra,(sp)		# we could use PUSH(ra)
	jal		get_uid
	lw		ra,(sp)		# restore ra
	addi	sp,sp,4		# we could use POP(ra)
	lw		a0(sp)		# we get out userid
	addi	sp,sp,4		# free local storage
	ret
main:
	jal		foo
	li		a7,1
	ecall
	li		a7,10
	ecall