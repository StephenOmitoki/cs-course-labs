# Uses
#    keyboard and display MMIO simulator and polling using direct (X,Y)
#
 	
.eqv	TCR,0xFFFF0008
.eqv	TDR,0xFFFF000C
.eqv	N,36
.eqv	NUM_GEN,8
.eqv 	rightDisplay,  0xffff0010
.eqv 	sleep,32
.eqv	DOZE,500
.eqv	BELL, 7

.eqv 	READ_INT,5
.eqv	PRINT_CHAR,11
.eqv	PRINT_STR,4
###################### M A C R O #################################
.macro push (%reg)
	addi	sp,sp,-4
	sw		%reg,(sp)
.end_macro

.macro pop (%reg)
	lw		%reg,(sp)
	addi	sp,sp,4
.end_macro	

.macro XY(%MESSX,%X,%MESSY,%Y)
	la	a0,%MESSX
	li	a7,PRINT_STR
	ecall
	li	a7,READ_INT
	ecall
	mv	%X,a0
	la	a0,%MESSY
	li	a7,PRINT_STR
	ecall
	li	a7,READ_INT
	ecall
	mv	%Y,a0
.end_macro

.macro DRAW_STR(%b)
	push(t0)
	push(t1)
	push(t2)
	
 	la	t2,%b
 poll:	lb	t1,TCR
 	andi	t1,t1,1
 	beqz 	t1,poll
 	lb	t1,(t2)
 	beqz	t1,done
 	li	t3,TDR
 	sw	t1,(t3)
 	addi	t2,t2,1
 	j 	poll
 done:
 	pop(t2)
 	pop(t1)
 	pop(t0)
 .end_macro
 
 ########################################################
.data
messx:	.string	"enter x or  -1 to stop ? "
messy:	.string	"enter y or -1 to stop ? "
star:	.string "*"
blank:	.string " "

.text
	mv		a3,zero
	ori		a3,a3,BELL

next:
	XY(messx,t0,messy, t1)
	
	sw		a3,TDR,s7
	DRAW_STR(blank)
		
	blt		t0,zero,done
	blt		t1,zero,done
	slli	t0,t0,20
	slli	t1,t1,8
	ori		t0,t0,BELL
	or		t0,t1,t0
	sw		t0,TDR,t1
	DRAW_STR(star)
	mv		a3,t0
	j		next
done:
	
