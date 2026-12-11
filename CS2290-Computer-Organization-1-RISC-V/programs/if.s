.data
x: .word 5
y: .word 1




.text

la t0, x
lw t1, (t0)

la t0, y
lw t2, (t0)

main:
      bne t1, t2, else
      addi t1, t1, 1
      j end_if
      
      
      
else:
     addi t1, t1, -1
           
end_if:
     mv a0, t1
     li a7, 1
     ecall
     
exit: 
    li a7, 10
    ecall     
           
                                 