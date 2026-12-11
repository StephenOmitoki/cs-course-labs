.data

.eqv i, 0
.eqv n,20

y: .word 0                #y starts at 0

.text

li t0, i                 #loop counter i =0;
li t1, n                 #loop limit n = 20;

la t2, y                 #t2 is now holding address of y

li t3, 3                 #increment value 3




while: 

bge t0,t1 endwhile          #while (t0 <t1) while(i < n){



store_y: 
 
	lw t4, 0(t2)        #load y into t4
        add t4, t4, t3      #t4 = y + 3
        sw   t4, 0(t2)      #store y from t4 back into t2
        addi t0, t0, 1      #i++ 
        j while
        
endwhile:  

	lw a0, 0(t2)     #load final y into a0
	li a7,1             #print int
	ecall


        li a7, 10          #exit
        ecall
    