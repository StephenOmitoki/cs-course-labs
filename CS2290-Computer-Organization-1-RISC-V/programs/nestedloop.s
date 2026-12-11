.data

y: .word 0


.text
     li t0, 0 
     li t1, 3
     
     la t4, y
     
outer:
	bge t0, t1, end_outer
	
	li t2, 0
	li t3, 4

inner:
        bge t2, t3, end_inner
        
        lw t5, 0(t4)
        addi t5,t5,1
        sw t5, 0(t4)
        
        addi t2,t2,1
        j inner
        
end_inner:
        addi t0, t0, 1
        j outer
                
end_outer:
        lw a0, 0(t4)
        li a7, 1
        ecall
        
        		
        li a7, 10
        ecall									
	
	     