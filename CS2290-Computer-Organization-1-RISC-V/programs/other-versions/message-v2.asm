.data

name:	.string	"PAUL MARY BILL DOUG"

action:	.string	" please come to office\n"

age:	.string "Enter your age "

.macro	printPerson(%who,%len)
	mv	a1,%who
	li	a2,%len
	li	a7,64
	ecall
.end_macro

.macro 	printString(%str)
	li	a7,4
	la	a0,%str
	ecall
.end_macro

.text
#first person
	la	t0,name
	li	a0,1
	printPerson(t0,4)
	printString(action)
		
#next person	
	addi	t0,t0,5
	li	a0,1
	printPerson(t0,4)
	printString(action)
		
# next person using different ecall

	addi	t0,t0,4
	sb	zero, 5(t0)
	
	mv	a0,t0
	la	a1,action
	li	a7,59
	ecall
	
	la	a0,age
	li	a7,51
	ecall
	