#
# how to deal with the readString issue 
#  ( stores the new line :(
#
.data

.eqv	BUFSIZE, 40

pre:	.ascii  "hello my name is "
buffer:	.space 	BUFSIZE
post:	.asciz	". what is yours? "

.macro GET_STR(%addr,%size)
	li 	a0,0  # 0 == stdin
	la	a1,%addr
	li	a2,%size
	li	a7,63
	ecall
.end_macro

.macro PRT_STR(%addr)
	la	a0,%addr
	li	a7,4
	ecall
.end_macro
	
.text
	GET_STR(buffer,BUFSIZE) 	# a0 will hold -1 if erro or actual number of characters read
#
# to get rid of newline, we need to write a null byte over it
#
	addi	a0,a0,-1	# \n appears at offset one less than #chars read
	la	t0,buffer	#
	add 	a0,a0,t0	# replace \n with \0
	li	t1,'\0'
	sb	t1,(a0)
	
	PRT_STR(pre)
	PRT_STR(post)
	
		
	 