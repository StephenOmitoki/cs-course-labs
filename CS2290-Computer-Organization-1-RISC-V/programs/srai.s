.data
  
.eqv x, 2
.eqv y, -24
  


.text

	li a7, x
	li a5, y
	#srai a0, a5,2
	sra a0,a5,a7
	
	
	
	li a7, 1  #print
	ecall
	
	li a0, 10 #exit
	ecall      