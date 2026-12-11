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
.eqv 	NUM_ROW,14
.eqv	NUM_COL,36 # includes  null byte
.data
board:
#                         1         2         3
#               12345678901234567890123456789012345
	.ascii "-----------------------------------\0"
 	.ascii "|                                 |\0"
 	.ascii "|                                 |\0" 	
  	.ascii "|                                 |\0"
  	.ascii "|                                 |\0"
  	.ascii "|                                 |\0"
  	.ascii "|                                 |\0"
   	.ascii "|                                 |\0"
  	.ascii "|                                 |\0"
  	.ascii "|                                 |\0"
    	.ascii "|                                 |\0"
  	.ascii "|                                 |\0"
  	.ascii "|                                 |\0"
 	.ascii "-----------------------------------\0" 	
 

###################### M A C R O #################################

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

.macro DRAW_STR
 poll:	lb	t1,TCR
 	andi	t1,t1,1
 	beqz 	t1,poll
 	lb	t1,(t2)
 	beqz	t1,done
 	li	t3,TDR
 	sb	t1,(t3)
 	addi	t2,t2,1
 	j 	poll
 done:
 .end_macro
 
 
 .macro DRAW_BOARD(%b)
 
	la		s7,%b
	li		t0,NUM_ROW
	li		t4,0
nextrow:	
	beqz		t0,fin
	mv		s3,t4
	slli		s3,s3,8
	ori		s3,s3,BELL	
	sw		s3,TDR,t1
	mv		t2,s7
	DRAW_STR
	addi		s7,s7,NUM_COL
	addi		t4,t4,1
	addi		t0,t0,-1
	j		nextrow
	
fin:
 .end_macro
 ########################################################
.data
messx:	.string	"enter x or  -1 to stop ? "
messy:	.string	"enter y or -1 to stop ? "
star:	.string "*"
spc:	.string " "

.text
	


	DRAW_BOARD(board)
next:
	XY(messx,t0,messy, t1)
#	sw		s3,TDR,s2
#	DRAW_STR(spc)
	blt		t0,zero,done
	blt		t1,zero,done
	slli		t0,t0,20
	slli		t1,t1,8
	ori		t0,t0,BELL
	or		t0,t1,t0
	sw		t0,TDR,t1
	mv  		s3,t0
	la		t2,star
	DRAW_STR
	j		next
done:
	
