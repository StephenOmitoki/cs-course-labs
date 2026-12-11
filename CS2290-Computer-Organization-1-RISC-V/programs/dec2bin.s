.data
num: 
       .word 11

.text
.global _start

_start: 
        lw a0, num
        mv a2, zero
L1:    
       andi t1, a0,  1 #t1 has the LSB
       slli a2,a2,1    #a2 will hold the binary value
       or a2,a2,t1
       srli a1,a0,1
       mv a0, a1
       bne a0, zero,L1
L2:   
       andi t1,a2,1 #t1 has the LSB
       srli a2,a2,1
       mv a0,t1
       li a7,1
       ecall
       bne a2, zero,L2
       li a7, 10
       ecall       
                   
                                 #output is 1011              