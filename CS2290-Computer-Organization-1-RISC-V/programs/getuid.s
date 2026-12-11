.data

.text
	j main
	
get_uid:
	li t0, 0xa
	sw t0,(a0)
	ret
	
foo: 
	addi sp, 

main:
	jal foo
	li a7, 1
	ecall
	li a7, 10
	ecall	
		 	 		 	 	