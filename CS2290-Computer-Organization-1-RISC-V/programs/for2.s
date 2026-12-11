.data
y: .word 0           #declare y

.eqv i, 0            #i =0 
.eqv n, 10           #n =10



.text

li t0, i            
li t1, n
li t4, 2

for: 
    bge t0, t1, endfor    #if i > 10, endfor
    
    la t3, y              
    lw t2, 0(t3)
    add t2, t2, t4      #y = y +2
    sw t2, 0(t3)
    
    addi t0, t0,1       #i++
    j for
    
    
    
    
    
    
    
    
    
    
    
    
    
endfor: 

    la t3, y
    lw a0, 0(t3)
    li a7, 1
    ecall

exit:
     li a7, 10
     ecall        