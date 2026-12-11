.data

A:	.byte 23
B:	.half 46
C: 	.word 97

 pByte:  .asciz "byte value is : "
 EOS1:
 
 pHalf:  .asciz "\nhalf value is : "
 EOS2:
 
 pWord:  .asciz "\nword value is : "
 EOS3:
 
.text
#  print 1st string
	li	a7,4
	la	a0,pByte
	ecall 
# print byte	
	lb	a0,A
	li	a7,1
	ecall
#print 2nd string
	li	a7,4
	la	a0,pHalf
	ecall 
#print half	
	lh	a0,B
	li	a7,1
	ecall
# print 3rd string	
	li	a7,4
	la	a0,pWord
	ecall 
#print word	
	lb	a0,C
	li	a7,1
	ecall
