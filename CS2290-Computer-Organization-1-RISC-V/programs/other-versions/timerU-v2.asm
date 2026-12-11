.eqv	timeCnt,0xFFFF0018
.eqv	delta,1000
.data

timerI:	.string "time!\n"

.text
	li		t0,delta
	lw 		a4,timeCnt
readAgain:	
	lw		a2,timeCnt
	sub		a3,a2,a4
	sub		a3,a3,t0
	blez	a3,readAgain
 	la		a0,timerI
 	li		a7,4
 	ecall
 	mv		a4,a2
 	j		readAgain