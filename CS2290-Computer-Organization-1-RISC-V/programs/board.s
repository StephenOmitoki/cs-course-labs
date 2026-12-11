# Uses
#    keyboard and display MMIO simulator and polling
#
 	
.eqv	TCR,0xFFFF0008
.eqv	TDR,0xFFFF000C
.eqv	N,36
.eqv	NUM_GEN,10

.data

.macro STR_LEN(%s,%len)
	la	t0,%s
	li	%len,0
next:	lb	t1,(t0)
	beq	t,zero,done
	addi	t0,t0,1
	addi	%len,%len,1
	j	next
done:
.end_macro

.macro DRAW_BOARD(%b)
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
 .end_macro
 
.macro OFFSET(%i,%j,%b,%off)
	la 	t1,%b
	mv	t2,%j
	add 	t1,t1,t2  # t1 == base + j
	mv	t2,%i
	li	t3,N
	mul	t2,t2,t3  # t2 = i*N
	add	%off,t1,t2
.end_macro

.macro SCR_PUT(%i,%j,%val,%b)
	OFFSET(%i,%j,%b,t1)
	sb	%val,0(t1)
.end_macro

.macro SCR_GET(%i,%j,%val,%b)
	OFFSET(%i,%j,%b,t1)
	lb	 %val,0(t1)
.end_macro

.macro CLR_SCR
	li	t0,TDR
	li	t1,12
	sw	t1,(t0)
.end_macro 

.macro SLEEP(%time)
	mv 	a0,%time
	li	a7,32
	ecall
.end_macro

board:
#                         1         2         3
#               12345678901234567890123456789012345
	.ascii "-----------------------------------\n"
 	.ascii "|                                 |\n"
 	.ascii "|                                 |\n" 	
  	.ascii "|                                 |\n"
  	.ascii "|                                 |\n"
  	.ascii "|                                 |\n"
  	.ascii "|                                 |\n"
   	.ascii "|                                 |\n"
  	.ascii "|                                 |\n"
  	.ascii "|                                 |\n"
    	.ascii "|                                 |\n"
  	.ascii "|                                 |\n"
  	.ascii "|                                 |\n"
 	.ascii "-----------------------------------\n" 	
 	.byte  0

	
 .text

	DRAW_BOARD(board)
	li	a4,NUM_GEN
	li	a5,1
for:
	beqz	a4,endfor
	mv	a0,a5
	mv	a1,a5
	li	a2,'*'
	SCR_PUT(a0,a1,a2,board)
	CLR_SCR
	DRAW_BOARD(board)	
	li	a2,' '
	SCR_PUT(a0,a1,a2,board)	
	addi	a4,a4,-1
	addi	a5,a5,1
	mv	t0,a0
	li	t1,100
	SLEEP(t1)
	mv	a0,t0
	j	for
	
endfor:
 	li	a7,10
 	ecall
