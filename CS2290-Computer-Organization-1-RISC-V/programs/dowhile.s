.data

y: .word 0


.text
              li t0, 0
              li t1, 20
      
dowhile:      
              la t3, y
              lw t2, 0(t3)
              
              addi t2, t2, 3
              sw t2, 0(t3)
              
              addi t0, t0, 1
              blt  t0,t1, dowhile

print:        la t3, y
              lw a0, 0(t3)
              li a7, 1
              ecall
              
exit:         li a7, 10
              ecall                                                                      
