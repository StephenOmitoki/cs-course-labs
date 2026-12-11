.eqv 	DOLLAR,100
.eqv 	QUARTER, 25
.eqv 	DIME, 10
.eqv 	NICKEL, 5

,.macro ITOA (%int,%str)
#
# converts integer in equivalent ascii string
#
# %int - register holding int
# %str - label of location to write to starting from end
#
#  uses : t0,t1,t2,t3
#
		li	t0,10
		la	t3,%str
		mv	t2,%int
		addi	t3,t3,-1
next:		beqz	t2,done
		remu	t1,t2,t0  # LS digit
		addi	t1,t1,'0'
		sb	t1,(t3)
		addi	t3,t3,-1
		divu	t2, t2,t0
		j 	next
done:		
.end_macro		

.data
query:		.string " Enter your purchase ( <=100 ) : "
response:	.ascii "\nYour change is "
		.ascii " 0"
change:		.ascii " cents\n"
		.ascii " 0"
quarter:	.ascii " quarter(s) \n"
		.ascii " 0"
dime:		.ascii	" dime(s) \n"
		.ascii " 0"
nickel:		.ascii	" nickel(s) \nand "
		.ascii " 0"
penny:		.ascii	" penn(y)(ies)\n"
		.byte 0

changeVal:	.byte 0	
	
.text
# prompt user
	la	a0,query
	li	a7,4
	ecall
# read purchase
	li	a7,5
	ecall
#
# compute change from 
#	
	li 	t0,DOLLAR
	sub	t0,t0,a0  # t0 = change
	sb	t0,changeVal,t1
	mv	a5,t0
	ITOA(a5,change)
# quarters
	li	t6,QUARTER
	divu	t4,a5,t6
	ITOA(t4,quarter)
	remu	a5,a5,t6
# dimes		
	li	t6,DIME
	divu	t4,a5,t6
	ITOA(t4,dime)
	remu	a5,a5,t6	
# nickels		
	li	t6,NICKEL
	divu	t4,a5,t6
	ITOA(t4,dime)
	remu	a5,a5,t6
#pennies	
	ITOA(a5,penny)	
# display response	
	la	a0,response
	li	a7,4
	ecall
		